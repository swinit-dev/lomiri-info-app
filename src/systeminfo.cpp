#include "systeminfo.h"

#include "osrelease.h"

#ifdef ENABLE_DEVICEINFO
#include <deviceinfo.h>
#endif

#include <QFile>
#include <QHash>
#include <QIcon>
#include <QSet>
#include <QStringList>
#include <QStandardPaths>
#include <QSysInfo>
#include <QUrl>

namespace {

QString firstEnvironmentValue(const QByteArrayList &names)
{
    for (const QByteArray &name : names) {
        const QString value = QString::fromLocal8Bit(qgetenv(name.constData())).trimmed();
        if (!value.isEmpty())
            return value;
    }
    return QString();
}

QString readTrimmed(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return QString();

    return QString::fromLocal8Bit(file.readAll()).remove(QChar(0)).simplified();
}

bool isPlaceholder(const QString &value)
{
    if (value.isEmpty())
        return true;

    const QString lower = value.toLower();
    const QStringList markers = {
        QStringLiteral("to be filled"),
        QStringLiteral("default string"),
        QStringLiteral("system product name"),
        QStringLiteral("system manufacturer"),
        QStringLiteral("not applicable"),
        QStringLiteral("unknown"),
        QStringLiteral("generic device"),
        QStringLiteral("generic halium device"),
        QStringLiteral("generic linux device")
    };

    for (const QString &marker : markers) {
        if (lower.contains(marker))
            return true;
    }

    return false;
}

QString resolveDeviceName()
{
#ifdef ENABLE_DEVICEINFO
    DeviceInfo info(DeviceInfo::PrintMode::None);
    const QString prettyName = QString::fromStdString(info.prettyName()).trimmed();
    if (!isPlaceholder(prettyName))
        return prettyName;
#endif

    const QString vendor = readTrimmed(QStringLiteral("/sys/devices/virtual/dmi/id/sys_vendor"));
    const QString product = readTrimmed(QStringLiteral("/sys/devices/virtual/dmi/id/product_name"));

    if (!isPlaceholder(product)) {
        if (isPlaceholder(vendor) || product.startsWith(vendor, Qt::CaseInsensitive))
            return product;
        return vendor + QLatin1Char(' ') + product;
    }

    const QString model = readTrimmed(QStringLiteral("/proc/device-tree/model"));
    return isPlaceholder(model) ? QString() : model;
}

QString locateLogo(const QString &name)
{
    if (QIcon::hasThemeIcon(name))
        return QStringLiteral("image://distro/") + name;

    const QStringList extensions = {
        QStringLiteral("png"),
        QStringLiteral("svg"),
        QStringLiteral("xpm")
    };

    for (const QString &extension : extensions) {
        const QString path = QStandardPaths::locate(
            QStandardPaths::GenericDataLocation,
            QStringLiteral("pixmaps/") + name + QLatin1Char('.') + extension);
        if (!path.isEmpty())
            return QUrl::fromLocalFile(path).toString();
    }

    return QString();
}

}

SystemInfo::SystemInfo(QObject *parent)
    : QObject(parent)
{
    const QHash<QString, QString> osRelease = readOsRelease();

    m_distroName = osRelease.value(QStringLiteral("NAME"));
    if (m_distroName.isEmpty())
        m_distroName = osRelease.value(QStringLiteral("PRETTY_NAME"));
    m_distroId = osRelease.value(QStringLiteral("ID"));
    m_distroVersion = osRelease.value(QStringLiteral("VERSION_ID"));
    m_distroCodename = osRelease.value(QStringLiteral("VERSION_CODENAME"));
    m_logoIconName = osRelease.value(QStringLiteral("LOGO"));
    m_deviceName = resolveDeviceName();

    readCpuInfo();
    readMemInfo();
}

QString SystemInfo::distroName() const
{
    return m_distroName;
}

QString SystemInfo::distroId() const
{
    return m_distroId;
}

QString SystemInfo::distroVersion() const
{
    return m_distroVersion;
}

QString SystemInfo::distroCodename() const
{
    return m_distroCodename;
}

QString SystemInfo::logoSource() const
{
    QStringList candidates;

    if (!m_logoIconName.isEmpty())
        candidates << m_logoIconName;

    if (!m_distroId.isEmpty()) {
        candidates << QStringLiteral("distributor-logo-") + m_distroId;
        candidates << m_distroId + QStringLiteral("-logo");
    }

    for (const QString &candidate : candidates) {
        const QString source = locateLogo(candidate);
        if (!source.isEmpty())
            return source;
    }

    return locateLogo(QStringLiteral("distributor-logo"));
}

QString SystemInfo::deviceName() const
{
    return m_deviceName;
}

QString SystemInfo::hostname() const
{
    return QSysInfo::machineHostName();
}

QString SystemInfo::kernel() const
{
    const QString type = QSysInfo::kernelType();
    const QString version = QSysInfo::kernelVersion();
    if (type.isEmpty())
        return version;

    const QString name = type.at(0).toUpper() + type.mid(1);
    return version.isEmpty() ? name : name + QLatin1Char(' ') + version;
}

QString SystemInfo::architecture() const
{
    return QSysInfo::currentCpuArchitecture();
}

QString SystemInfo::cpuModel() const
{
    return m_cpuModel;
}

int SystemInfo::cpuCores() const
{
    return m_cpuCores;
}

int SystemInfo::cpuThreads() const
{
    return m_cpuThreads;
}

QString SystemInfo::totalMemory() const
{
    if (m_memoryKiB == 0)
        return QString();

    const double gib = static_cast<double>(m_memoryKiB) / (1024.0 * 1024.0);
    return QString::number(gib, 'f', 1) + QStringLiteral(" GiB");
}

QString SystemInfo::desktopName() const
{
    return firstEnvironmentValue({"XDG_CURRENT_DESKTOP", "XDG_SESSION_DESKTOP"});
}

QString SystemInfo::sessionType() const
{
    return firstEnvironmentValue({"XDG_SESSION_TYPE"});
}

void SystemInfo::readCpuInfo()
{
    QFile file(QStringLiteral("/proc/cpuinfo"));
    if (!file.open(QIODevice::ReadOnly))
        return;

    const QStringList lines = QString::fromLocal8Bit(file.readAll()).split(QLatin1Char('\n'));
    QSet<QString> physicalCores;
    QString physicalId;
    QString fallbackModel;

    for (const QString &line : lines) {
        const int colon = line.indexOf(QLatin1Char(':'));
        if (colon < 0)
            continue;

        const QString key = line.left(colon).trimmed();
        const QString value = line.mid(colon + 1).simplified();

        if (key == QLatin1String("processor")) {
            ++m_cpuThreads;
        } else if (key == QLatin1String("model name")) {
            if (m_cpuModel.isEmpty())
                m_cpuModel = value;
        } else if (key == QLatin1String("physical id")) {
            physicalId = value;
        } else if (key == QLatin1String("core id")) {
            physicalCores.insert(physicalId + QLatin1Char(':') + value);
        } else if (key == QLatin1String("Hardware") || key == QLatin1String("Model")) {
            if (fallbackModel.isEmpty())
                fallbackModel = value;
        }
    }

    if (m_cpuModel.isEmpty())
        m_cpuModel = fallbackModel;

    m_cpuCores = physicalCores.isEmpty() ? m_cpuThreads : physicalCores.size();
}

void SystemInfo::readMemInfo()
{
    QFile file(QStringLiteral("/proc/meminfo"));
    if (!file.open(QIODevice::ReadOnly))
        return;

    const QStringList lines = QString::fromLocal8Bit(file.readAll()).split(QLatin1Char('\n'));
    const QString prefix = QStringLiteral("MemTotal:");

    for (const QString &line : lines) {
        if (!line.startsWith(prefix))
            continue;

        const QStringList parts = line.mid(prefix.size()).simplified().split(QLatin1Char(' '));
        if (!parts.isEmpty())
            m_memoryKiB = parts.first().toULongLong();
        return;
    }
}
