#include "Protocol.h"

#include <QStringList>

namespace scqt {

QString formatSize(const std::optional<qint64> &size) {
    if (!size.has_value()) {
        return {};
    }

    double value = static_cast<double>(*size);
    const QStringList units = {
        QStringLiteral("B"),
        QStringLiteral("KB"),
        QStringLiteral("MB"),
        QStringLiteral("GB"),
        QStringLiteral("TB"),
    };
    for (const QString &unit : units) {
        if (value < 1024.0 || unit == QStringLiteral("TB")) {
            if (unit == QStringLiteral("B")) {
                return QStringLiteral("%1 B").arg(static_cast<qint64>(value));
            }
            return QStringLiteral("%1 %2").arg(value, 0, 'f', 1).arg(unit);
        }
        value /= 1024.0;
    }
    return {};
}

} // namespace scqt
