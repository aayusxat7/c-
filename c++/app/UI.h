#ifndef UI_H
#define UI_H

#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QTextEdit>
#include <QPushButton>
#include <QMessageBox>
#include <QApplication>
#include <QFont>
#include <QFrame>
#include <QScrollArea>
#include <QSplitter>
#include <QPixmap>
#include <QDialog>
#include <QStackedWidget>
#include <QProgressBar>
#include <QLineEdit>
#include <QComboBox>
#include <QListWidget>
#include <QGroupBox>
#include <QCheckBox>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>
#include <QTimer>

#include "Theme.h"
#include "ChallengeEngine.h"
#include "Validator.h"
#include "HintSystem.h"
#include "ProgressTracker.h"
#include "LocalStorageManager.h"

/**
 * FailFirstUI - Main Application Window
 * 
 * A modern, clean GUI for the Fail First programming education application.
 * Features a monochromatic blue design with smooth transitions and professional styling.
 */
class FailFirstUI : public QMainWindow {
    Q_OBJECT

public:
    FailFirstUI(QWidget* parent = nullptr);
    ~FailFirstUI();
    
    void initialize();

private:
    // ========================================================================
    // CORE COMPONENTS
    // ========================================================================
    
    ChallengeEngine* challengeEngine;
    Validator* validator;
    HintSystem* hintSystem;
    ProgressTracker* progressTracker;
    LocalStorageManager* localStorage;
    
    // ========================================================================
    // MAIN LAYOUT
    // ========================================================================
    
    QWidget* centralWidget;
    QStackedWidget* stackedWidget;

    QHBoxLayout* mainLayout; // Changed to Horizontal for Sidebar + Content
    
    // ========================================================================
    // SIDEBAR WIDGETS (New)
    // ========================================================================
    
    QWidget* sidebarWidget;
    QVBoxLayout* sidebarLayout;
    QLabel* sidebarUserLabel;
    QLabel* pointsLabel; // Gamification
    
    // Sidebar Nav Buttons
    QPushButton* navDashboardBtn;
    QPushButton* navLearnBtn;
    QPushButton* navPracticeBtn;
    QPushButton* navSettingsBtn;
    QPushButton* navLogoutBtn;
    
    void setSidebarEnabled(bool enabled);
    
    // ========================================================================
    // LOGIN SCREEN WIDGETS
    // ========================================================================
    
    QWidget* loginWidget;
    QVBoxLayout* loginLayout;
    QLabel* loginTitle;
    QLabel* loginSubtitle;
    QLineEdit* usernameInput;
    QLineEdit* passwordInput;
    QCheckBox* rememberMeCheckbox;
    QPushButton* newUserButton;
    QPushButton* loginButton;
    QLabel* loginErrorLabel;
    QProgressBar* loginProgress;
    QComboBox* userSelect;
    
    // ========================================================================
    // SPLASH SCREEN WIDGETS
    // ========================================================================
    
    QWidget* splashWidget;
    QLabel* splashLabel;
    QTimer* splashTimer;
    
    // ========================================================================
    // LANGUAGE SELECTION SCREEN WIDGETS
    // ========================================================================
    
    QWidget* languageWidget;
    QVBoxLayout* languageLayout;
    QLabel* languageTitle;
    QLabel* languageSubtitle;
    QGridLayout* languageGrid;
    QGroupBox* languageGroup;
    QLabel* currentLanguageLabel;
    
    // ========================================================================
    // TUTORIAL SCREEN WIDGETS
    // ========================================================================
    
    QWidget* tutorialWidget;
    QVBoxLayout* tutorialLayout;
    QLabel* tutorialTitle;
    QLabel* tutorialContent;
    QPushButton* startButton;
    QProgressBar* tutorialProgress;
    QPushButton* tutorialNextButton;
    QPushButton* tutorialPrevButton;
    
    int currentTutorialStep;
    QStringList tutorialSteps;

    QStringList tutorialTitles;
    std::map<std::string, QStringList> languageTutorials; // New: Language specific tutorials
    std::string pendingLanguageSelection; // To store language while showing tutorial
    
    // ========================================================================
    // MAIN APP SCREEN WIDGETS
    // ========================================================================
    
    QWidget* mainWidget;
    QVBoxLayout* mainAppLayout;
    
    // Header (Removed in favor of Sidebar)
    // QHBoxLayout* headerLayout; 
    // ... items moved to sidebar
    // Header (Removed in favor of Sidebar)
    // QHBoxLayout* headerLayout; 
    // ... items moved to sidebar
    
    QWidget* contentAreaWidget;
    QVBoxLayout* contentAreaLayout;
    
    // Progress
    QLabel* progressLabel;
    
    // Challenge Display
    QLabel* questionLabel;
    QLabel* buggyCodeLabel;
    QTextEdit* buggyCodeDisplay;
    QLabel* studentCodeLabel;
    QTextEdit* studentCodeEditor;
    
    // Action Buttons
    QHBoxLayout* buttonLayout;
    QPushButton* checkButton;
    QPushButton* nextButton;
    QPushButton* resetButton;
    
    // Feedback
    QLabel* feedbackLabel;
    QLabel* hintLabel;
    
    // ========================================================================
    // CREDITS SCREEN WIDGETS
    // ========================================================================
    
    QWidget* creditsWidget;
    QVBoxLayout* creditsLayout;
    QLabel* creditsTitle;
    QLabel* developerLabel;
    QLabel* versionLabel;
    QLabel* copyrightLabel;
    QPushButton* backToMainButton;
    
    // ========================================================================
    // SETUP METHODS
    // ========================================================================
    

    void setupUI();
    void setupFonts();
    void setupSidebar(); // New
    void setupLogin();
    void setupLanguageSelection();
    void setupTutorial();
    void setupSplashScreen(); // New
    void setupMainApp();
    void setupCredits();
    
    void switchToScreen(QWidget* screen); // New: Animated transition
    
    // ========================================================================
    // HELPER METHODS
    // ========================================================================
    
    // Widget creation helpers

    QPushButton* createStyledButton(const QString& text, const char* bgColor, const char* hoverColor);
    QPushButton* createSidebarButton(const QString& text, const QString& icon, bool isActive = false); // Emoji/Text version
    QPushButton* createSidebarButton(const QString& text, const QIcon& icon, bool isActive = false);   // Image/Icon version
    QLabel* createStyledLabel(const QString& text, int fontSize, const char* color, int fontWeight = Theme::WEIGHT_REGULAR);
    QWidget* createLanguageCard(const LanguageInfo& lang);
    
    // Layout helpers
    void addSpacer(QVBoxLayout* layout, int height = Theme::SPACING_LG);
    void addDivider(QVBoxLayout* layout);
    
    // ========================================================================
    // LOGIN METHODS
    // ========================================================================
    
    void showLogin();
    void createNewUser();
    void loginUser();
    void enhancedLogin();
    void logout();
    void updateUserDisplay();
    void validateLoginInput();
    
    // ========================================================================
    // LANGUAGE SELECTION METHODS
    // ========================================================================
    
    void showLanguageSelection();
    void selectLanguage(const std::string& languageCode);
    void updateLanguageDisplay();
    void showConceptExplanation(const std::string& concept);
    
    // ========================================================================
    // TUTORIAL METHODS
    // ========================================================================
    

    void showTutorial(); // Restored
    void setupLanguageTutorials(); // New
    void startLanguageTutorial(const std::string& language); // New
    void nextTutorialStep();
    void previousTutorialStep();
    
    // ========================================================================
    // MAIN APP METHODS
    // ========================================================================
    
    void loadCurrentChallenge();
    void updateProgressDisplay();
    void checkSolution();
    void nextChallenge();
    void resetChallenge();
    
    // ========================================================================
    // CREDITS METHODS
    // ========================================================================
    
    void showCredits();
};

#endif // UI_H
