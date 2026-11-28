#pragma once

#include <QObject>
#include <QString>

class SystemInfo : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QString distroName READ distroName CONSTANT)
    Q_PROPERTY(QString distroId READ distroId CONSTANT)
    Q_PROPERTY(QString distroVersion READ distroVersion CONSTANT)
    Q_PROPERTY(QString distroCodename READ distroCodename CONSTANT)
    Q_PROPERTY(QString logoSource READ logoSource CONSTANT)
    Q_PROPERTY(QString deviceName READ deviceName CONSTANT)
    Q_PROPERTY(QString hostname READ hostname CONSTANT)
    Q_PROPERTY(QString kernel READ kernel CONSTANT)
    Q_PROPERTY(QString architecture READ architecture CONSTANT)
    Q_PROPERTY(QString cpuModel READ cpuModel CONSTANT)
    Q_PROPERTY(int cpuCores READ cpuCores CONSTANT)
    Q_PROPERTY(int cpuThreads READ cpuThreads CONSTANT)
    Q_PROPERTY(QString totalMemory READ totalMemory CONSTANT)
    Q_PROPERTY(QString desktopName READ desktopName CONSTANT)
    Q_PROPERTY(QString sessionType READ sessionType CONSTANT)

public:
    explicit SystemInfo(QObject *parent = nullptr);

    QString distroName() const;
    QString distroId() const;
    QString distroVersion() const;
    QString distroCodename() const;
    QString logoSource() const;
    QString deviceName() const;
    QString hostname() const;
    QString kernel() const;
    QString architecture() const;
    QString cpuModel() const;
    int cpuCores() const;
    int cpuThreads() const;
    QString totalMemory() const;
    QString desktopName() const;
    QString sessionType() const;

private:
    void readCpuInfo();
    void readMemInfo();

    QString m_distroName;
    QString m_distroId;
    QString m_distroVersion;
    QString m_distroCodename;
    QString m_logoIconName;
    QString m_deviceName;
    QString m_cpuModel;
    int m_cpuCores = 0;
    int m_cpuThreads = 0;
    quint64 m_memoryKiB = 0;
};
