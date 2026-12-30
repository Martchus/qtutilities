#ifndef DIALOGS_QT_UTILITIES_QTSETTINGS_H
#define DIALOGS_QT_UTILITIES_QTSETTINGS_H

#include "../global.h"

#if defined(QT_UTILITIES_GUI_QTWIDGETS)
#include "./optionpage.h"
#endif

#include <QtGlobal>

#include <memory>

QT_FORWARD_DECLARE_CLASS(QFontDialog)
QT_FORWARD_DECLARE_CLASS(QSettings)
QT_FORWARD_DECLARE_CLASS(QString)

namespace QtUtilities {

class OptionCategory;
struct QtSettingsData;

#if defined(QT_UTILITIES_GUI_QTWIDGETS)
BEGIN_DECLARE_EXPORTED_UI_FILE_BASED_OPTION_PAGE_CUSTOM_CTOR(QT_UTILITIES_EXPORT, QtAppearanceOptionPage)
public:
explicit QtAppearanceOptionPage(QtSettingsData &settings, QWidget *parentWidget = nullptr);

private:
DECLARE_SETUP_WIDGETS
QtSettingsData & m_settings;
QFontDialog *m_fontDialog;
END_DECLARE_OPTION_PAGE

BEGIN_DECLARE_EXPORTED_UI_FILE_BASED_OPTION_PAGE_CUSTOM_CTOR(QT_UTILITIES_EXPORT, QtLanguageOptionPage)
public:
explicit QtLanguageOptionPage(QtSettingsData &settings, QWidget *parentWidget = nullptr);

private:
DECLARE_SETUP_WIDGETS
QtSettingsData & m_settings;
END_DECLARE_OPTION_PAGE

BEGIN_DECLARE_EXPORTED_UI_FILE_BASED_OPTION_PAGE_CUSTOM_CTOR(QT_UTILITIES_EXPORT, QtEnvOptionPage)
public:
explicit QtEnvOptionPage(QtSettingsData &settings, QWidget *parentWidget = nullptr);

private:
DECLARE_SETUP_WIDGETS
QtSettingsData & m_settings;
END_DECLARE_OPTION_PAGE
#endif

class QT_UTILITIES_EXPORT QtSettings {
public:
    QtSettings();
    ~QtSettings();

#if defined(QT_UTILITIES_GUI_QTWIDGETS)
    void disableNotices();
    void setRetranslatable(bool retranslatable);
#endif
    void restore(QSettings &settings);
    void save(QSettings &settings) const;
    void apply();
    void reapplyDefaultIconTheme(bool isPaletteDark);
    void reevaluatePaletteAndDefaultIconTheme();
    bool isPaletteDark();
    bool hasCustomFont() const;
    bool hasLocaleChanged() const;
    operator QtSettingsData &() const;

    OptionCategory *category();

private:
    std::unique_ptr<QtSettingsData> m_d;
};

QT_UTILITIES_EXPORT QString sslBackendInfo();
} // namespace QtUtilities

#if defined(QT_UTILITIES_GUI_QTWIDGETS)
DECLARE_EXTERN_UI_FILE_BASED_OPTION_PAGE(QtAppearanceOptionPage)
DECLARE_EXTERN_UI_FILE_BASED_OPTION_PAGE(QtLanguageOptionPage)
DECLARE_EXTERN_UI_FILE_BASED_OPTION_PAGE(QtEnvOptionPage)
#endif

#endif // DIALOGS_QT_UTILITIES_QTSETTINGS_H
