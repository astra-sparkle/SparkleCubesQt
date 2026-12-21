#pragma once

#include <QColor>
#include <QHash>
#include <QObject>
#include <QSettings>
#include <QString>

namespace scqt {

class ThemeManager : public QObject {
    Q_OBJECT

    Q_PROPERTY(QString mode READ mode NOTIFY changed)
    Q_PROPERTY(QString accent READ accent NOTIFY changed)
    Q_PROPERTY(QString onAccent READ onAccent NOTIFY changed)
    Q_PROPERTY(QString background READ background NOTIFY changed)
    Q_PROPERTY(QString surface READ surface NOTIFY changed)
    Q_PROPERTY(QString card READ card NOTIFY changed)
    Q_PROPERTY(QString border READ border NOTIFY changed)
    Q_PROPERTY(QString text READ text NOTIFY changed)
    Q_PROPERTY(QString muted READ muted NOTIFY changed)
    Q_PROPERTY(QString success READ success NOTIFY changed)
    Q_PROPERTY(QString warning READ warning NOTIFY changed)
    Q_PROPERTY(QString danger READ danger NOTIFY changed)

public:
    explicit ThemeManager(QObject *parent = nullptr);

    QString mode() const { return mode_; }
    QString accent() const;
    QString onAccent() const;
    QString background() const { return hex("background"); }
    QString surface() const { return hex("surface"); }
    QString card() const { return hex("card"); }
    QString border() const { return hex("border"); }
    QString text() const { return hex("text"); }
    QString muted() const { return hex("muted"); }
    QString success() const { return hex("success"); }
    QString warning() const { return hex("warning"); }
    QString danger() const { return hex("danger"); }

    Q_INVOKABLE void setMode(const QString &mode);

signals:
    void changed();

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void recompute();
    QHash<QString, QColor> resolveTokens() const;
    QColor systemHighlight() const;
    QString hex(const QString &name) const;

    QSettings settings_;
    QString mode_;
    QHash<QString, QColor> tokens_;
    QColor accent_;
};

} // namespace scqt
