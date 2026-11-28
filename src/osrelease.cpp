#include "osrelease.h"

#include <QFile>
#include <QStringList>
#include <QTextStream>

namespace {

QString unquote(const QString &raw)
{
    QString value = raw.trimmed();
    if (value.size() < 2)
        return value;

    const QChar quote = value.at(0);
    if ((quote != QLatin1Char('"') && quote != QLatin1Char('\''))
        || value.at(value.size() - 1) != quote)
        return value;

    value = value.mid(1, value.size() - 2);

    QString result;
    result.reserve(value.size());
    for (int i = 0; i < value.size(); ++i) {
        if (value.at(i) == QLatin1Char('\\') && i + 1 < value.size())
            ++i;
        result.append(value.at(i));
    }
    return result;
}

}

QHash<QString, QString> readOsRelease()
{
    const QStringList paths = {
        QStringLiteral("/etc/os-release"),
        QStringLiteral("/usr/lib/os-release")
    };

    QHash<QString, QString> values;

    for (const QString &path : paths) {
        QFile file(path);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
            continue;

        QTextStream in(&file);
        while (!in.atEnd()) {
            const QString line = in.readLine().trimmed();
            if (line.isEmpty() || line.startsWith(QLatin1Char('#')))
                continue;

            const int separator = line.indexOf(QLatin1Char('='));
            if (separator <= 0)
                continue;

            values.insert(line.left(separator).trimmed(), unquote(line.mid(separator + 1)));
        }
        break;
    }

    return values;
}
