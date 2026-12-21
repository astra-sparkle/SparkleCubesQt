#pragma once

#include <QString>
#include <optional>

namespace scqt {

QString formatSize(const std::optional<qint64> &size);

} // namespace scqt
