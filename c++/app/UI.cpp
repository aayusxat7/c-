#include "UI.h"
#include <QApplication>
#include <QScreen>
#include <QStyleFactory>

// ============================================================================
// CONSTRUCTOR & DESTRUCTOR
// ============================================================================

FailFirstUI::FailFirstUI(QWidget* parent) 
    : QMainWindow(parent), 
      challengeEngine(nullptr), 
      validator(nullptr),
      hintSystem(nullptr), 
      progressTracker(nullptr), 
      localStorage(nullptr),
      currentTutorialStep(0) {
    
    // Initialize core components
    challengeEngine = new ChallengeEngine("data/");
    validator = new Validator();
    hintSystem = new HintSystem();
    progressTracker = new ProgressTracker("user/");
    localStorage = new LocalStorageManager();
    
    setupUI();
    setupFonts();
}

FailFirstUI::~FailFirstUI() {
    delete challengeEngine;
    delete validator;
    delete hintSystem;
    delete progressTracker;
    delete localStorage;
}

// ============================================================================
// INITIALIZATION
// ============================================================================

void FailFirstUI::initialize() {
    // Initialize challenge engine
    if (!challengeEngine->loadChallenges()) {
        QMessageBox::critical(this, "Error", "No challenge files found in data/ directory!");
        QApplication::quit();
        return;
    }
    
    // Initialize progress tracker
    progressTracker->loadProgress();
    
    // Initialize tutorial content
    setupLanguageTutorials(); // New
    
    // Default Main Tutorial
    tutorialTitles << "Welcome to Fail First" 
                   << "Game Rules" 
                   << "How to Win";
    
    // Updated concise tutorial text
    tutorialSteps << "Yo! Welcome to Fail First 🚀\n\nThis ain't your grandma's coding class. We learn by DEBUGGING. Breaking things is part of the process.\n\nReady to gain some XP? Click Next."
                  << "Game Rules:\n\n1. Pick a language (Python, C++, etc.)\n2. Perform a mini-tutorial (+5 XP each step)\n3. Fix the broken code (+15 XP)\n4. Climb the ranks!\n\nSimple right?"
                  << "Winning:\n\n• Hints cost you nothing (for now)\n• Reset if you mess up\n• Share your high score\n\nLet's get this bread! 🍞";
    
    // Start with Splash Screen
    switchToScreen(splashWidget);
    
    // Start Splash Timer (Fade in and wait)
    QTimer::singleShot(500, [this]() {
        // Find splash logo and label effects
        QGraphicsOpacityEffect* labelEffect = static_cast<QGraphicsOpacityEffect*>(splashLabel->graphicsEffect());
        
        // Find logo (it's the first widget in the layout's items, or we can find it by type)
        QLabel* logoLabel = splashWidget->findChild<QLabel*>(); // This will find splashLogo
        QGraphicsOpacityEffect* logoEffect = logoLabel ? static_cast<QGraphicsOpacityEffect*>(logoLabel->graphicsEffect()) : nullptr;

        if (labelEffect) {
            QPropertyAnimation* anim = new QPropertyAnimation(labelEffect, "opacity");
            anim->setDuration(1500);
            anim->setStartValue(0.0);
            anim->setEndValue(1.0);
            anim->setEasingCurve(QEasingCurve::InOutQuad);
            anim->start(QAbstractAnimation::DeleteWhenStopped);
        }

        if (logoEffect) {
            QPropertyAnimation* anim = new QPropertyAnimation(logoEffect, "opacity");
            anim->setDuration(1500);
            anim->setStartValue(0.0);
            anim->setEndValue(1.0);
            anim->setEasingCurve(QEasingCurve::InOutQuad);
            anim->start(QAbstractAnimation::DeleteWhenStopped);
        }
    });

    QTimer::singleShot(3500, [this]() {
        // Transition to Login or Dashboard (Auto-login check)
        std::string lastUser = localStorage->getLastSessionUser();
        
        if (!lastUser.empty()) {
            if (progressTracker->switchUser(lastUser)) {
                setSidebarEnabled(true);
                updateUserDisplay();
                updateLanguageDisplay();
                switchToScreen(languageWidget);
                return;
            }
        }
        
        // No session or failed to switch, show login
        if (progressTracker->getCurrentUser().empty()) {
            setSidebarEnabled(false);
            switchToScreen(loginWidget);
        } else {
            setSidebarEnabled(true);
            updateUserDisplay();
            updateLanguageDisplay();
            switchToScreen(languageWidget);
        }
    });
}

// ============================================================================
// MAIN UI SETUP
// ============================================================================

void FailFirstUI::setupUI() {
    centralWidget = new QWidget();
    setCentralWidget(centralWidget);
    
    // Horizontal Layout: Sidebar | Content
    mainLayout = new QHBoxLayout(centralWidget); // Changed to QHBoxLayout
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    
    // 1. Setup Sidebar (Fixed Left)
    setupSidebar(); // New
    
    // 2. Setup Content Area (Expandable Right)
    contentAreaWidget = new QWidget();
    contentAreaLayout = new QVBoxLayout(contentAreaWidget);
    contentAreaLayout->setSpacing(0);
    contentAreaLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->addWidget(contentAreaWidget);
    
    // Gradient Background for Content Area
    contentAreaWidget->setStyleSheet(QString(
        "QWidget { "
        "  background: qlineargradient(x1:0, y1:0, x2:1, y2:1, "
        "    stop:0 %1, stop:1 %2); "
        "}"
    ).arg(Theme::WHITE).arg(Theme::GRAY_50));

    // Create stacked widget for different screens
    stackedWidget = new QStackedWidget();
    contentAreaLayout->addWidget(stackedWidget);
    
    // Setup all screens
    setupSplashScreen();
    setupLogin();
    setupLanguageSelection();
    setupTutorial();
    setupMainApp();
    setupCredits();
    
    // Window configuration
    setWindowTitle("Fail First - Learn Programming Through Debugging");
    setWindowIcon(QIcon("fail_first.jpg"));
    setMinimumSize(1200, 800); // Increased size for sidebar
    resize(1280, 800);
    
    // Center window on screen
    QRect screenGeometry = QApplication::primaryScreen()->geometry();
    int x = (screenGeometry.width() - width()) / 2;
    int y = (screenGeometry.height() - height()) / 2;
    move(x, y);
}

void FailFirstUI::setupSidebar() {
    sidebarWidget = new QWidget();
    sidebarWidget->setFixedWidth(280);
    sidebarWidget->setStyleSheet(QString("QWidget { background: %1; border-right: 1px solid %2; }")
                                 .arg(Theme::SIDEBAR_BG).arg(Theme::GRAY_200));
    
    sidebarLayout = new QVBoxLayout(sidebarWidget);
    sidebarLayout->setSpacing(Theme::SPACING_MD);
    sidebarLayout->setContentsMargins(Theme::SPACING_LG, Theme::SPACING_XL, 
                                      Theme::SPACING_LG, Theme::SPACING_XL);
    
    // 1. Logo Area
    QLabel* logo = new QLabel();
    QPixmap logoPixmap("fail_first.jpg");
    if (!logoPixmap.isNull()) {
        logo = new QLabel();
        logo->setPixmap(logoPixmap.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    } else {
        logo->setText("🚀"); 
        logo->setStyleSheet("font-size: 40px;");
    }
    
    QLabel* appName = createStyledLabel("Fail First", Theme::FONT_XL, Theme::PRIMARY_900, Theme::WEIGHT_BOLD);
    
    QHBoxLayout* logoLayout = new QHBoxLayout();
    logoLayout->addWidget(logo);
    logoLayout->addWidget(appName);
    logoLayout->addStretch();
    sidebarLayout->addLayout(logoLayout);
    
    addSpacer(sidebarLayout, Theme::SPACING_XL);
    
    // 2. User Profile Card (Gen-Z Style)
    QWidget* userCard = new QWidget();
    userCard->setStyleSheet(QString(
        "QWidget { background: %1; border-radius: %2px; padding: %3px; }"
    ).arg(Theme::WHITE).arg(Theme::RADIUS_LG).arg(Theme::SPACING_MD));
    
    QVBoxLayout* userLayout = new QVBoxLayout(userCard);
    sidebarUserLabel = createStyledLabel("Guest", Theme::FONT_MD, Theme::GRAY_900, Theme::WEIGHT_BOLD);
    
    // Points Pill
    QWidget* pointsPill = new QWidget();
    pointsPill->setStyleSheet(QString(
        "QWidget { background: %1; border-radius: 12px; }"
    ).arg(Theme::ACCENT_PURPLE));
    QHBoxLayout* pillLayout = new QHBoxLayout(pointsPill);
    pillLayout->setContentsMargins(8, 2, 8, 2);
    
    pointsLabel = createStyledLabel("0 XP", Theme::FONT_SM, Theme::WHITE, Theme::WEIGHT_BOLD);
    pillLayout->addWidget(pointsLabel);
    
    userLayout->addWidget(sidebarUserLabel);
    userLayout->addWidget(pointsPill, 0, Qt::AlignLeft);
    
    sidebarLayout->addWidget(userCard);
    
    addSpacer(sidebarLayout, Theme::SPACING_XL);
    
    // 3. Navigation Buttons
    navDashboardBtn = createSidebarButton("Dashboard", "🏠", true);
    connect(navDashboardBtn, &QPushButton::clicked, [this](){
        switchToScreen(languageWidget);
    });
    sidebarLayout->addWidget(navDashboardBtn);
    
    navLearnBtn = createSidebarButton("Learn", "📚");
    connect(navLearnBtn, &QPushButton::clicked, this, &FailFirstUI::showTutorial);
    sidebarLayout->addWidget(navLearnBtn);
    
    navPracticeBtn = createSidebarButton("Practice", "💻");
    connect(navPracticeBtn, &QPushButton::clicked, [this](){
        // Logic to return to last challenge or select language
        switchToScreen(mainWidget);
    });
    sidebarLayout->addWidget(navPracticeBtn);
    
    sidebarLayout->addStretch();
    
    // 4. Bottom Actions
    QIcon settingsIcon("fail_first.jpg");
    navSettingsBtn = createSidebarButton("Settings", settingsIcon);
    sidebarLayout->addWidget(navSettingsBtn);
    
    navLogoutBtn = createSidebarButton("Logout", "🚪");
    connect(navLogoutBtn, &QPushButton::clicked, this, &FailFirstUI::logout);
    sidebarLayout->addWidget(navLogoutBtn);
    
    // Start with sidebar disabled
    setSidebarEnabled(false);
    
    mainLayout->addWidget(sidebarWidget);
}

void FailFirstUI::setSidebarEnabled(bool enabled) {
    navDashboardBtn->setEnabled(enabled);
    navLearnBtn->setEnabled(enabled);
    navPracticeBtn->setEnabled(enabled);
    navSettingsBtn->setEnabled(enabled);
    navLogoutBtn->setEnabled(enabled);
    
    // Styling for disabled state using GraphicsEffect
    QGraphicsOpacityEffect* effect = qobject_cast<QGraphicsOpacityEffect*>(sidebarWidget->graphicsEffect());
    if (!effect) {
        effect = new QGraphicsOpacityEffect(sidebarWidget);
        sidebarWidget->setGraphicsEffect(effect);
    }
    
    if (!enabled) {
        effect->setOpacity(0.6);
    } else {
        effect->setOpacity(1.0);
    }
}

void FailFirstUI::setupFonts() {
    QFont defaultFont = QApplication::font();
    defaultFont.setFamily(Theme::FONT_FAMILY);
    defaultFont.setPointSize(Theme::FONT_MD);
    QApplication::setFont(defaultFont);
}

// ============================================================================
// LOGIN SCREEN
// ============================================================================

void FailFirstUI::setupLogin() {
    loginWidget = new QWidget();
    loginLayout = new QVBoxLayout(loginWidget);
    loginLayout->setSpacing(Theme::SPACING_LG);
    loginLayout->setContentsMargins(Theme::SPACING_XXL, Theme::SPACING_XXL, 
                                    Theme::SPACING_XXL, Theme::SPACING_XXL);
    
    loginWidget->setStyleSheet(QString("QWidget { background: %1; }").arg(Theme::WHITE));
    
    // Add vertical spacer
    loginLayout->addStretch();
    
    // Create centered card
    QWidget* loginCard = new QWidget();
    QVBoxLayout* cardLayout = new QVBoxLayout(loginCard);
    cardLayout->setSpacing(Theme::SPACING_LG);
    cardLayout->setContentsMargins(Theme::SPACING_XXL, Theme::SPACING_XXL,
                                   Theme::SPACING_XXL, Theme::SPACING_XXL);
    
    loginCard->setStyleSheet(QString(
        "QWidget { "
        "  background: %1; "
        "  border: 1px solid %2; "
        "  border-radius: %3px; "
        "}"
    ).arg(Theme::WHITE).arg(Theme::PRIMARY_200).arg(Theme::RADIUS_LG));
    
    loginCard->setMaximumWidth(500);
    
    // Title
    loginTitle = createStyledLabel("Welcome to Fail First", Theme::FONT_XXXL, 
                                   Theme::PRIMARY_800, Theme::WEIGHT_BOLD);
    loginTitle->setAlignment(Qt::AlignCenter);
    cardLayout->addWidget(loginTitle);
    
    // Subtitle
    loginSubtitle = createStyledLabel("Learn programming through debugging", 
                                      Theme::FONT_LG, Theme::GRAY_600);
    loginSubtitle->setAlignment(Qt::AlignCenter);
    cardLayout->addWidget(loginSubtitle);
    
    addSpacer(cardLayout, Theme::SPACING_MD);
    
    // Username input
    QLabel* usernameLabel = createStyledLabel("Username", Theme::FONT_SM, 
                                              Theme::GRAY_700, Theme::WEIGHT_MEDIUM);
    cardLayout->addWidget(usernameLabel);
    
    usernameInput = new QLineEdit();
    usernameInput->setPlaceholderText("Enter your username...");
    usernameInput->setStyleSheet(Theme::createInputStyle());
    usernameInput->setMinimumHeight(44);
    cardLayout->addWidget(usernameInput);
    
    // Password input
    QLabel* passwordLabel = createStyledLabel("Password", Theme::FONT_SM, 
                                              Theme::GRAY_700, Theme::WEIGHT_MEDIUM);
    cardLayout->addWidget(passwordLabel);
    
    passwordInput = new QLineEdit();
    passwordInput->setPlaceholderText("Enter your password...");
    passwordInput->setEchoMode(QLineEdit::Password);
    passwordInput->setStyleSheet(Theme::createInputStyle());
    passwordInput->setMinimumHeight(44);
    cardLayout->addWidget(passwordInput);
    
    // Remember me checkbox
    rememberMeCheckbox = new QCheckBox("Remember me");
    rememberMeCheckbox->setStyleSheet(QString(
        "QCheckBox { "
        "  font-size: %1px; "
        "  color: %2; "
        "  spacing: %3px; "
        "} "
        "QCheckBox::indicator { "
        "  width: 18px; "
        "  height: 18px; "
        "  border: 2px solid %4; "
        "  border-radius: %5px; "
        "  background: %6; "
        "} "
        "QCheckBox::indicator:checked { "
        "  background: %7; "
        "  border-color: %7; "
        "}"
    ).arg(Theme::FONT_SM).arg(Theme::GRAY_700).arg(Theme::SPACING_SM)
     .arg(Theme::GRAY_400).arg(Theme::RADIUS_SM).arg(Theme::WHITE)
     .arg(Theme::PRIMARY_500));
    cardLayout->addWidget(rememberMeCheckbox);
    
    // Buttons layout
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(Theme::SPACING_MD);
    
    // Create Buttons
    newUserButton = createStyledButton("Create Account", Theme::PRIMARY_400, Theme::PRIMARY_500);
    newUserButton->setMinimumHeight(44);
    newUserButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    connect(newUserButton, &QPushButton::clicked, this, &FailFirstUI::createNewUser);
    buttonLayout->addWidget(newUserButton);
    
    loginButton = createStyledButton("Login", Theme::PRIMARY_600, Theme::PRIMARY_700);
    loginButton->setMinimumHeight(44);
    loginButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    connect(loginButton, &QPushButton::clicked, this, &FailFirstUI::enhancedLogin);
    buttonLayout->addWidget(loginButton);
    
    cardLayout->addLayout(buttonLayout);
    
    // Error label and Progress bar - below buttons
    loginErrorLabel = new QLabel();
    loginErrorLabel->setVisible(false);
    loginErrorLabel->setStyleSheet(Theme::createAlertStyle(
        Theme::ERROR_BG, Theme::ERROR_TEXT, Theme::ERROR_BORDER));
    loginErrorLabel->setWordWrap(true);
    cardLayout->addWidget(loginErrorLabel);
    
    loginProgress = new QProgressBar();
    loginProgress->setVisible(false);
    loginProgress->setStyleSheet(Theme::createProgressBarStyle());
    loginProgress->setMinimumHeight(8);
    loginProgress->setTextVisible(false);
    cardLayout->addWidget(loginProgress);
    
    // Connect text changes to clear errors (UX Polish)
    connect(usernameInput, &QLineEdit::textChanged, [this]() {
        loginErrorLabel->setVisible(false);
    });
    connect(passwordInput, &QLineEdit::textChanged, [this]() {
        loginErrorLabel->setVisible(false);
    });
    
    // Center the card
    QHBoxLayout* centerLayout = new QHBoxLayout();
    centerLayout->addStretch();
    centerLayout->addWidget(loginCard);
    centerLayout->addStretch();
    
    loginLayout->addLayout(centerLayout);
    
    // Developer Credit
    addSpacer(loginLayout, Theme::SPACING_LG);
    QLabel* devCredit = createStyledLabel("Created by Aayush Bhandari", Theme::FONT_SM, Theme::GRAY_500);
    devCredit->setAlignment(Qt::AlignCenter);
    loginLayout->addWidget(devCredit);
    
    loginLayout->addStretch();
    
    stackedWidget->addWidget(loginWidget);
}


// ============================================================================
// SIDEBAR & HEADER UPDATE HELPERS
// ============================================================================

void FailFirstUI::updateUserDisplay() {
    std::string user = progressTracker->getCurrentUser();
    if (!user.empty()) {
        sidebarUserLabel->setText(QString::fromStdString(user));
        int points = progressTracker->getTotalPoints();
        pointsLabel->setText(QString::number(points) + " XP");
        
        // Update generic labels if needed (though sidebar handles main display now)
        // Update generic labels if needed (though sidebar handles main display now)
        // if (currentUserLabel) { currentUserLabel->setText(...); } // Removed legacy usage
    }
}

// ============================================================================
// LANGUAGE SELECTION SCREEN
// ============================================================================

void FailFirstUI::setupLanguageSelection() {
    languageWidget = new QWidget();
    languageLayout = new QVBoxLayout(languageWidget);
    languageLayout->setSpacing(Theme::SPACING_XL);
    languageLayout->setContentsMargins(Theme::SPACING_XXL, Theme::SPACING_XXL,
                                       Theme::SPACING_XXL, Theme::SPACING_XXL);
    
    languageWidget->setStyleSheet(QString("QWidget { background: %1; }").arg(Theme::WHITE));
    
    // Title
    languageTitle = createStyledLabel("Select Programming Language", Theme::FONT_XXXL,
                                      Theme::PRIMARY_800, Theme::WEIGHT_BOLD);
    languageTitle->setAlignment(Qt::AlignCenter);
    languageLayout->addWidget(languageTitle);
    
    // Subtitle
    languageSubtitle = createStyledLabel("Choose a language to start learning and debugging",
                                         Theme::FONT_LG, Theme::GRAY_600);
    languageSubtitle->setAlignment(Qt::AlignCenter);
    languageLayout->addWidget(languageSubtitle);
    
    addSpacer(languageLayout, Theme::SPACING_LG);
    
    // Language grid
    languageGroup = new QGroupBox();
    languageGroup->setStyleSheet("QGroupBox { border: none; background: transparent; }");
    languageGrid = new QGridLayout(languageGroup);
    languageGrid->setSpacing(Theme::SPACING_LG);
    
    std::map<std::string, LanguageInfo> languages = progressTracker->getAvailableLanguages();
    int row = 0, col = 0;
    
    for (const auto& pair : languages) {
        QWidget* langCard = createLanguageCard(pair.second);
        languageGrid->addWidget(langCard, row, col);
        
        col++;
        if (col >= 4) {
            col = 0;
            row++;
        }
    }
    
    languageLayout->addWidget(languageGroup);
    languageLayout->addStretch();
    
    stackedWidget->addWidget(languageWidget);
}

QWidget* FailFirstUI::createLanguageCard(const LanguageInfo& lang) {
    QWidget* card = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(card);
    layout->setSpacing(Theme::SPACING_MD);
    layout->setContentsMargins(Theme::SPACING_LG, Theme::SPACING_LG,
                               Theme::SPACING_LG, Theme::SPACING_LG);
    
    // Language emoji/icon
    QLabel* iconLabel = new QLabel();
    if (lang.code == "cpp") iconLabel->setText("⚙️");
    else if (lang.code == "python") iconLabel->setText("🐍");
    else if (lang.code == "javascript") iconLabel->setText("🌐");
    else if (lang.code == "java") iconLabel->setText("☕");
    else if (lang.code == "csharp") iconLabel->setText("💎");
    else if (lang.code == "go") iconLabel->setText("🐹");
    else if (lang.code == "rust") iconLabel->setText("🦀");
    else if (lang.code == "swift") iconLabel->setText("🍎");
    
    iconLabel->setStyleSheet(QString("QLabel { font-size: 48px; }"));
    iconLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(iconLabel);
    
    // Language name
    QLabel* nameLabel = createStyledLabel(QString::fromStdString(lang.name),
                                          Theme::FONT_XL, Theme::PRIMARY_800,
                                          Theme::WEIGHT_SEMIBOLD);
    nameLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(nameLabel);
    
    // Description
    QLabel* descLabel = createStyledLabel(QString::fromStdString(lang.description),
                                          Theme::FONT_SM, Theme::GRAY_600);
    descLabel->setAlignment(Qt::AlignCenter);
    descLabel->setWordWrap(true);
    descLabel->setMinimumHeight(40);
    layout->addWidget(descLabel);
    
    // Select button
    QPushButton* selectBtn = createStyledButton("Start Journey", Theme::PRIMARY_500, Theme::PRIMARY_600);
    selectBtn->setMinimumHeight(40);
    connect(selectBtn, &QPushButton::clicked, [this, lang]() {
        startLanguageTutorial(lang.code);
    });
    layout->addWidget(selectBtn);
    
    // Card styling with hover effect
    card->setStyleSheet(QString(
        "QWidget { "
        "  background: %1; "
        "  border: 2px solid %2; "
        "  border-radius: %3px; "
        "} "
        "QWidget:hover { "
        "  border-color: %4; "
        "  background: %5; "
        "}"
    ).arg(Theme::WHITE).arg(Theme::PRIMARY_200).arg(Theme::RADIUS_LG)
     .arg(Theme::PRIMARY_500).arg(Theme::PRIMARY_50));
    
    return card;
}

// ============================================================================
// TUTORIAL SCREEN
// ============================================================================

void FailFirstUI::setupTutorial() {
    tutorialWidget = new QWidget();
    tutorialLayout = new QVBoxLayout(tutorialWidget);
    tutorialLayout->setSpacing(Theme::SPACING_XL);
    tutorialLayout->setContentsMargins(Theme::SPACING_XXL, Theme::SPACING_XXL,
                                       Theme::SPACING_XXL, Theme::SPACING_XXL);
    
    tutorialWidget->setStyleSheet(QString("QWidget { background: %1; }").arg(Theme::WHITE));
    
    // Add vertical spacer
    tutorialLayout->addStretch();
    
    // Title
    tutorialTitle = createStyledLabel("Welcome to Fail First", Theme::FONT_XXXL,
                                      Theme::PRIMARY_800, Theme::WEIGHT_BOLD);
    tutorialTitle->setAlignment(Qt::AlignCenter);
    tutorialLayout->addWidget(tutorialTitle);
    
    // Content
    tutorialContent = createStyledLabel("", Theme::FONT_LG, Theme::GRAY_700);
    tutorialContent->setWordWrap(true);
    tutorialContent->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    tutorialContent->setMinimumHeight(300);
    tutorialContent->setMaximumWidth(800);
    tutorialContent->setStyleSheet(QString(
        "QLabel { "
        "  background: %1; "
        "  color: %5; "
        "  padding: %2px; "
        "  border-radius: %3px; "
        "  border: 1px solid %4; "
        "  line-height: 1.8; "
        "}"
    ).arg(Theme::GRAY_50).arg(Theme::SPACING_XL).arg(Theme::RADIUS_LG)
     .arg(Theme::GRAY_200).arg(Theme::GRAY_800));
    
    QHBoxLayout* contentCenter = new QHBoxLayout();
    contentCenter->addStretch();
    contentCenter->addWidget(tutorialContent);
    contentCenter->addStretch();
    tutorialLayout->addLayout(contentCenter);
    
    // Progress bar
    tutorialProgress = new QProgressBar();
    tutorialProgress->setRange(0, 4);
    tutorialProgress->setValue(0);
    tutorialProgress->setStyleSheet(Theme::createProgressBarStyle());
    tutorialProgress->setMinimumHeight(12);
    tutorialProgress->setMaximumWidth(600);
    tutorialProgress->setTextVisible(false);
    
    QHBoxLayout* progressCenter = new QHBoxLayout();
    progressCenter->addStretch();
    progressCenter->addWidget(tutorialProgress);
    progressCenter->addStretch();
    tutorialLayout->addLayout(progressCenter);
    
    // Navigation buttons
    QHBoxLayout* navLayout = new QHBoxLayout();
    navLayout->setSpacing(Theme::SPACING_MD);
    
    tutorialPrevButton = createStyledButton("Previous", Theme::GRAY_400, Theme::GRAY_500);
    tutorialPrevButton->setMinimumHeight(44);
    tutorialPrevButton->setEnabled(false);
    connect(tutorialPrevButton, &QPushButton::clicked, this, &FailFirstUI::previousTutorialStep);
    navLayout->addWidget(tutorialPrevButton);
    
    navLayout->addStretch();
    
    tutorialNextButton = createStyledButton("Next", Theme::PRIMARY_500, Theme::PRIMARY_600);
    tutorialNextButton->setMinimumHeight(44);
    connect(tutorialNextButton, &QPushButton::clicked, this, &FailFirstUI::nextTutorialStep);
    navLayout->addWidget(tutorialNextButton);
    
    startButton = createStyledButton("Start Learning", Theme::PRIMARY_700, Theme::PRIMARY_800);
    startButton->setMinimumHeight(44);
    startButton->setVisible(false);
    connect(startButton, &QPushButton::clicked, [this]() {
        if (!pendingLanguageSelection.empty()) {
             selectLanguage(pendingLanguageSelection);
             pendingLanguageSelection = ""; // Reset
        } else {
             switchToScreen(languageWidget);
        }
    });
    navLayout->addWidget(startButton);
    
    QWidget* navContainer = new QWidget();
    navContainer->setLayout(navLayout);
    navContainer->setMaximumWidth(600);
    
    QHBoxLayout* navCenter = new QHBoxLayout();
    navCenter->addStretch();
    navCenter->addWidget(navContainer);
    navCenter->addStretch();
    tutorialLayout->addLayout(navCenter);
    
    tutorialLayout->addStretch();
    
    stackedWidget->addWidget(tutorialWidget);
}

// ============================================================================
// MAIN APP SCREEN
// ============================================================================

void FailFirstUI::setupMainApp() {
    mainWidget = new QWidget();
    mainAppLayout = new QVBoxLayout(mainWidget);
    mainAppLayout->setSpacing(0);
    mainAppLayout->setContentsMargins(0, 0, 0, 0);
    
    mainWidget->setStyleSheet(QString("QWidget { background: transparent; }")); // Transparent to show gradient
    
    // Create scroll area for main content
    QScrollArea* scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setStyleSheet("QScrollArea { border: none; background: transparent; }");
    
    QWidget* scrollWidget = new QWidget();
    // Transparent background for scroll widget too
    scrollWidget->setStyleSheet("QWidget { background: transparent; }");
    
    QVBoxLayout* scrollLayout = new QVBoxLayout(scrollWidget);
    scrollLayout->setSpacing(Theme::SPACING_LG);
    scrollLayout->setContentsMargins(Theme::SPACING_XL, Theme::SPACING_LG,
                                     Theme::SPACING_XL, Theme::SPACING_LG);
    
    // HEADER REMOVED - functionality moved to Sidebar
    // We can add a simple "Current Task" header if needed
    
    QWidget* challengeHeader = new QWidget();
    QHBoxLayout* headerLayout = new QHBoxLayout(challengeHeader);
    
    QLabel* pageTitle = createStyledLabel("Practice Arena", Theme::FONT_XXL, Theme::PRIMARY_900, Theme::WEIGHT_BOLD);
    headerLayout->addWidget(pageTitle);
    headerLayout->addStretch();
    
    // Language Badge
    currentLanguageLabel = new QLabel();
    currentLanguageLabel->setStyleSheet(QString(
        "QLabel { background: %1; color: %2; padding: 6px 12px; border-radius: 12px; font-weight: bold; }"
    ).arg(Theme::PRIMARY_100).arg(Theme::PRIMARY_800));
    headerLayout->addWidget(currentLanguageLabel);
    
    scrollLayout->addWidget(challengeHeader);
    
    addDivider(scrollLayout);
    
    // Progress section
    progressLabel = new QLabel("Progress: 0/0 challenges completed");
    progressLabel->setStyleSheet(QString(
        "QLabel { "
        "  background: %1; "
        "  color: %2; "
        "  padding: %3px %4px; "
        "  border-radius: %5px; "
        "  border: 1px solid %6; "
        "  font-size: %7px; "
        "  font-weight: %8; "
        "}"
    ).arg(Theme::WHITE).arg(Theme::PRIMARY_800).arg(Theme::SPACING_MD)
     .arg(Theme::SPACING_LG).arg(Theme::RADIUS_MD).arg(Theme::PRIMARY_200)
     .arg(Theme::FONT_MD).arg(Theme::WEIGHT_MEDIUM));
    progressLabel->setAlignment(Qt::AlignCenter);
    scrollLayout->addWidget(progressLabel);
    
    // Question section
    questionLabel = new QLabel("Question will appear here...");
    questionLabel->setWordWrap(true);
    questionLabel->setStyleSheet(QString(
        "QLabel { "
        "  background: %1; "
        "  color: %2; "
        "  padding: %3px; "
        "  border-radius: %4px; "
        "  border: 1px solid %5; "
        "  font-size: %6px; "
        "  line-height: 1.6; "
        "}"
    ).arg(Theme::WHITE).arg(Theme::GRAY_900).arg(Theme::SPACING_LG)
     .arg(Theme::RADIUS_MD).arg(Theme::PRIMARY_200).arg(Theme::FONT_LG));
    questionLabel->setMinimumHeight(80);
    scrollLayout->addWidget(questionLabel);
    
    // Buggy code section
    buggyCodeLabel = createStyledLabel("Buggy Code:", Theme::FONT_MD,
                                       Theme::PRIMARY_800, Theme::WEIGHT_SEMIBOLD);
    scrollLayout->addWidget(buggyCodeLabel);
    
    buggyCodeDisplay = new QTextEdit();
    buggyCodeDisplay->setReadOnly(true);
    buggyCodeDisplay->setMinimumHeight(180);
    buggyCodeDisplay->setMaximumHeight(400);
    buggyCodeDisplay->setStyleSheet(QString(
        "QTextEdit { "
        "  font-family: %1; "
        "  font-size: %2px; "
        "  background: %3; "
        "  color: %4; "
        "  border: 1px solid %5; "
        "  border-radius: %6px; "
        "  padding: %7px; "
        "}"
    ).arg(Theme::FONT_MONO).arg(Theme::FONT_MD).arg(Theme::GRAY_50)
     .arg(Theme::GRAY_900).arg(Theme::GRAY_300).arg(Theme::RADIUS_MD)
     .arg(Theme::SPACING_MD));
    scrollLayout->addWidget(buggyCodeDisplay);
    
    // Student code section
    studentCodeLabel = createStyledLabel("Your Solution:", Theme::FONT_MD,
                                         Theme::PRIMARY_800, Theme::WEIGHT_SEMIBOLD);
    scrollLayout->addWidget(studentCodeLabel);
    
    studentCodeEditor = new QTextEdit();
    studentCodeEditor->setMinimumHeight(220);
    studentCodeEditor->setMaximumHeight(500);
    studentCodeEditor->setPlaceholderText("Type your corrected code here...");
    studentCodeEditor->setStyleSheet(QString(
        "QTextEdit { "
        "  font-family: %1; "
        "  font-size: %2px; "
        "  background: %3; "
        "  color: %4; "
        "  border: 2px solid %5; "
        "  border-radius: %6px; "
        "  padding: %7px; "
        "  selection-background-color: %8; "
        "  selection-color: %9; "
        "} "
        "QTextEdit:focus { "
        "  border-color: %10; "
        "}"
    ).arg(Theme::FONT_MONO).arg(Theme::FONT_MD).arg(Theme::WHITE)
     .arg(Theme::GRAY_900).arg(Theme::PRIMARY_300).arg(Theme::RADIUS_MD)
     .arg(Theme::SPACING_MD).arg(Theme::PRIMARY_500).arg(Theme::WHITE)
     .arg(Theme::PRIMARY_600));
    scrollLayout->addWidget(studentCodeEditor);
    
    // Action buttons
    buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(Theme::SPACING_MD);
    
    checkButton = createStyledButton("Check Solution", Theme::PRIMARY_500, Theme::PRIMARY_600);
    checkButton->setMinimumHeight(44);
    connect(checkButton, &QPushButton::clicked, this, &FailFirstUI::checkSolution);
    buttonLayout->addWidget(checkButton);
    
    resetButton = createStyledButton("Reset", Theme::GRAY_500, Theme::GRAY_600);
    resetButton->setMinimumHeight(44);
    connect(resetButton, &QPushButton::clicked, this, &FailFirstUI::resetChallenge);
    buttonLayout->addWidget(resetButton);
    
    nextButton = createStyledButton("Next Challenge", Theme::PRIMARY_700, Theme::PRIMARY_800);
    nextButton->setMinimumHeight(44);
    nextButton->setEnabled(false);
    connect(nextButton, &QPushButton::clicked, this, &FailFirstUI::nextChallenge);
    buttonLayout->addWidget(nextButton);
    
    buttonLayout->addStretch();
    scrollLayout->addLayout(buttonLayout);
    
    // Feedback section
    feedbackLabel = new QLabel("");
    feedbackLabel->setWordWrap(true);
    feedbackLabel->setMinimumHeight(60);
    scrollLayout->addWidget(feedbackLabel);
    
    // Hint section
    hintLabel = new QLabel("");
    hintLabel->setWordWrap(true);
    hintLabel->setStyleSheet(Theme::createAlertStyle(
        Theme::WARNING_BG, Theme::WARNING_TEXT, Theme::WARNING_BORDER));
    hintLabel->setMinimumHeight(60);
    scrollLayout->addWidget(hintLabel);
    
    scrollLayout->addStretch();
    
    scrollArea->setWidget(scrollWidget);
    mainAppLayout->addWidget(scrollArea);
    
    stackedWidget->addWidget(mainWidget);
}

// ============================================================================
// CREDITS SCREEN
// ============================================================================

void FailFirstUI::setupCredits() {
    creditsWidget = new QWidget();
    creditsLayout = new QVBoxLayout(creditsWidget);
    creditsLayout->setSpacing(Theme::SPACING_XL);
    creditsLayout->setContentsMargins(Theme::SPACING_XXL, Theme::SPACING_XXL,
                                      Theme::SPACING_XXL, Theme::SPACING_XXL);
    
    creditsWidget->setStyleSheet(QString("QWidget { background: %1; }").arg(Theme::WHITE));
    
    creditsLayout->addStretch();
    
    // Title
    creditsTitle = createStyledLabel("About Fail First", Theme::FONT_XXXL,
                                     Theme::PRIMARY_800, Theme::WEIGHT_BOLD);
    creditsTitle->setAlignment(Qt::AlignCenter);
    creditsLayout->addWidget(creditsTitle);
    
    addSpacer(creditsLayout, Theme::SPACING_LG);
    
    // Developer
    developerLabel = createStyledLabel("Developed by Aayush Bhandari", Theme::FONT_XL,
                                       Theme::GRAY_700, Theme::WEIGHT_MEDIUM);
    developerLabel->setAlignment(Qt::AlignCenter);
    creditsLayout->addWidget(developerLabel);
    
    // Version
    versionLabel = createStyledLabel("Version 1.0.0", Theme::FONT_LG, Theme::GRAY_600);
    versionLabel->setAlignment(Qt::AlignCenter);
    creditsLayout->addWidget(versionLabel);
    
    addSpacer(creditsLayout, Theme::SPACING_XL);
    
    // Description
    QLabel* description = createStyledLabel(
        "Fail First is an innovative educational application designed to teach programming through debugging. "
        "Instead of memorizing syntax, students learn by fixing real code problems across 8 programming languages.",
        Theme::FONT_MD, Theme::GRAY_700);
    description->setAlignment(Qt::AlignCenter);
    description->setWordWrap(true);
    description->setMaximumWidth(700);
    
    QHBoxLayout* descCenter = new QHBoxLayout();
    descCenter->addStretch();
    descCenter->addWidget(description);
    descCenter->addStretch();
    creditsLayout->addLayout(descCenter);
    
    addSpacer(creditsLayout, Theme::SPACING_LG);
    
    // Features
    QLabel* featuresTitle = createStyledLabel("Key Features", Theme::FONT_XL,
                                              Theme::PRIMARY_800, Theme::WEIGHT_SEMIBOLD);
    featuresTitle->setAlignment(Qt::AlignCenter);
    creditsLayout->addWidget(featuresTitle);
    
    QLabel* features = createStyledLabel(
        "• 8 Programming Languages (C++, Python, JavaScript, Java, C#, Go, Rust, Swift)\\n"
        "• 48 Progressive Challenges (6 levels per language)\\n"
        "• Multi-User Support with Secure Local Storage\\n"
        "• Language-Specific Explanations and Hints\\n"
        "• Modern UI with Monochromatic Design\\n"
        "• Cross-Platform Support (Windows, macOS, Linux)",
        Theme::FONT_MD, Theme::GRAY_700);
    features->setAlignment(Qt::AlignCenter);
    features->setMaximumWidth(600);
    
    QHBoxLayout* featuresCenter = new QHBoxLayout();
    featuresCenter->addStretch();
    featuresCenter->addWidget(features);
    featuresCenter->addStretch();
    creditsLayout->addLayout(featuresCenter);
    
    addSpacer(creditsLayout, Theme::SPACING_XL);
    
    // Copyright
    copyrightLabel = createStyledLabel("© 2024 Aayush Bhandari. All rights reserved.",
                                       Theme::FONT_SM, Theme::GRAY_500);
    copyrightLabel->setAlignment(Qt::AlignCenter);
    creditsLayout->addWidget(copyrightLabel);
    
    addSpacer(creditsLayout, Theme::SPACING_LG);
    
    // Back button
    backToMainButton = createStyledButton("Back to Main", Theme::PRIMARY_500, Theme::PRIMARY_600);
    backToMainButton->setMinimumHeight(44);
    backToMainButton->setMaximumWidth(200);
    connect(backToMainButton, &QPushButton::clicked, [this]() {
        switchToScreen(mainWidget);
    });
    
    QHBoxLayout* btnCenter = new QHBoxLayout();
    btnCenter->addStretch();
    btnCenter->addWidget(backToMainButton);
    btnCenter->addStretch();
    creditsLayout->addLayout(btnCenter);
    
    creditsLayout->addStretch();
    
    stackedWidget->addWidget(creditsWidget);
}

// ============================================================================
// HELPER METHODS
// ============================================================================

QPushButton* FailFirstUI::createStyledButton(const QString& text, 
                                             const char* bgColor, 
                                             const char* hoverColor) {
    QPushButton* btn = new QPushButton(text);
    btn->setStyleSheet(Theme::createButtonStyle(bgColor, hoverColor));
    btn->setCursor(Qt::PointingHandCursor);
    return btn;
}

QLabel* FailFirstUI::createStyledLabel(const QString& text, int fontSize,
                                       const char* color, int fontWeight) {
    QLabel* label = new QLabel(text);
    label->setStyleSheet(Theme::createLabelStyle(fontSize, color, fontWeight));
    return label;
}

void FailFirstUI::addSpacer(QVBoxLayout* layout, int height) {
    QWidget* spacer = new QWidget();
    spacer->setFixedHeight(height);
    spacer->setStyleSheet("QWidget { background: transparent; }");
    layout->addWidget(spacer);
}

void FailFirstUI::addDivider(QVBoxLayout* layout) {
    QFrame* line = new QFrame();
    line->setFrameShape(QFrame::HLine);
    line->setStyleSheet(QString("QFrame { background: %1; height: 1px; border: none; }")
                       .arg(Theme::GRAY_300));
    layout->addWidget(line);
}

// ============================================================================
// LOGIN METHODS
// ============================================================================

void FailFirstUI::createNewUser() {
    QString username = usernameInput->text().trimmed();
    QString password = passwordInput->text();
    
    loginErrorLabel->setVisible(false);
    
    if (username.isEmpty()) {
        loginErrorLabel->setText("Please enter a username");
        loginErrorLabel->setVisible(true);
        return;
    }
    
    if (password.isEmpty()) {
        loginErrorLabel->setText("Please enter a password");
        loginErrorLabel->setVisible(true);
        return;
    }
    
    if (username.contains(",") || username.contains("\\n")) {
        loginErrorLabel->setText("Username cannot contain commas or newlines");
        loginErrorLabel->setVisible(true);
        return;
    }
    
    if (username.length() < 3) {
        loginErrorLabel->setText("Username must be at least 3 characters");
        loginErrorLabel->setVisible(true);
        return;
    }
    
    if (password.length() < 4) {
        loginErrorLabel->setText("Password must be at least 4 characters");
        loginErrorLabel->setVisible(true);
        return;
    }
    
    std::string stdUsername = username.toStdString();
    std::string stdPassword = password.toStdString();
    
    loginProgress->setVisible(true);
    loginProgress->setRange(0, 0);
    
    if (localStorage->createUser(stdUsername, stdPassword)) {
        progressTracker->createUser(stdUsername);
        
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("Character Unlocked 🎮");
        msgBox.setText("Welcome to the squad, " + username + "!\n\nTime to clear some levels.");
        msgBox.setIcon(QMessageBox::Information);
        msgBox.setStyleSheet(QString(
            "QMessageBox { background: %1; } "
            "QPushButton { %2 }"
        ).arg(Theme::WHITE).arg(Theme::createButtonStyle()));
        msgBox.exec();
        
        setSidebarEnabled(true); // Unlock sidebar
        updateUserDisplay();
        loginProgress->setVisible(false);
        switchToScreen(languageWidget);
    } else {
        loginErrorLabel->setText("The username '" + username + "' is already taken");
        loginErrorLabel->setVisible(true);
        loginProgress->setVisible(false);
    }
}

void FailFirstUI::enhancedLogin() {
    QString username = usernameInput->text().trimmed();
    QString password = passwordInput->text();
    
    loginErrorLabel->setVisible(false);
    
    if (username.isEmpty()) {
        loginErrorLabel->setText("Please enter a username");
        loginErrorLabel->setVisible(true);
        return;
    }
    
    if (password.isEmpty()) {
        loginErrorLabel->setText("Please enter a password");
        loginErrorLabel->setVisible(true);
        return;
    }
    
    loginProgress->setVisible(true);
    loginProgress->setRange(0, 0);
    
    if (localStorage->validateUser(username.toStdString(), password.toStdString())) {
        if (progressTracker->switchUser(username.toStdString())) {
            updateUserDisplay();
            updateLanguageDisplay();
            
            if (rememberMeCheckbox->isChecked()) {
                localStorage->createSession(username.toStdString());
            }
            
            UserCredentials creds = localStorage->getUserCredentials(username.toStdString());
            creds.lastLogin = localStorage->getCurrentTimestamp();
            localStorage->updateUserCredentials(creds);
            
            // Gen-Z Login Feedback
            QMessageBox msgBox(this);
            msgBox.setWindowTitle("Access Granted 🔓");
            msgBox.setText("Welcome back, " + username + "!\n\nLet's get this bread. 🍞");
            msgBox.setIcon(QMessageBox::Information);
            msgBox.setStyleSheet(QString(
                "QMessageBox { background: %1; } "
                "QPushButton { %2 }"
            ).arg(Theme::WHITE).arg(Theme::createButtonStyle()));
            msgBox.exec();
            
            setSidebarEnabled(true); // Unlock sidebar
            switchToScreen(languageWidget);
            loginProgress->setVisible(false);
        } else {
            loginErrorLabel->setText("Failed to switch user");
            loginErrorLabel->setVisible(true);
            loginProgress->setVisible(false);
        }
    } else {
        loginErrorLabel->setText("Invalid username or password");
        loginErrorLabel->setVisible(true);
        loginProgress->setVisible(false);
    }
}

void FailFirstUI::logout() {
    progressTracker->switchUser("");
    
    usernameInput->clear();
    passwordInput->clear();
    rememberMeCheckbox->setChecked(false);
    loginErrorLabel->setVisible(false);
    loginProgress->setVisible(false);
    
    switchToScreen(loginWidget);
}



void FailFirstUI::showLogin() {
    switchToScreen(loginWidget);
}

void FailFirstUI::loginUser() {
    // Legacy method - redirects to enhancedLogin
    enhancedLogin();
}

void FailFirstUI::validateLoginInput() {
    // Real-time validation (can be connected to textChanged signals)
    QString username = usernameInput->text().trimmed();
    QString password = passwordInput->text();
    
    if (username.length() > 0 && username.length() < 3) {
        loginErrorLabel->setText("Username must be at least 3 characters");
        loginErrorLabel->setVisible(true);
    } else if (password.length() > 0 && password.length() < 4) {
        loginErrorLabel->setText("Password must be at least 4 characters");
        loginErrorLabel->setVisible(true);
    } else {
        loginErrorLabel->setVisible(false);
    }
}

// ============================================================================
// LANGUAGE SELECTION METHODS
// ============================================================================

void FailFirstUI::selectLanguage(const std::string& languageCode) {
    progressTracker->setCurrentLanguage(languageCode);
    updateLanguageDisplay();
    
    // Load challenges for the specific language
    if (!challengeEngine->loadChallenges(languageCode)) {
        QMessageBox::warning(this, "Warning", 
            "No challenges found for " + QString::fromStdString(languageCode));
    }
    
    switchToScreen(mainWidget);
    loadCurrentChallenge();
    updateProgressDisplay();
}

void FailFirstUI::updateLanguageDisplay() {
    std::string currentLang = progressTracker->getCurrentLanguage();
    LanguageInfo langInfo = progressTracker->getCurrentLanguageInfo();
    
    if (!langInfo.name.empty()) {
        currentLanguageLabel->setText("📚 " + QString::fromStdString(langInfo.name));
    } else {
        currentLanguageLabel->setText("No language");
    }
}

void FailFirstUI::showLanguageSelection() {
    switchToScreen(languageWidget);
}

void FailFirstUI::showConceptExplanation(const std::string& concept) {
    std::string explanation = progressTracker->getLanguageExplanation(concept);
    
    QDialog* dialog = new QDialog(this);
    dialog->setWindowTitle("Concept Explanation");
    dialog->setModal(true);
    dialog->resize(700, 500);
    dialog->setStyleSheet(QString("QDialog { background: %1; }").arg(Theme::WHITE));
    
    QVBoxLayout* layout = new QVBoxLayout(dialog);
    layout->setSpacing(Theme::SPACING_LG);
    layout->setContentsMargins(Theme::SPACING_XL, Theme::SPACING_XL,
                               Theme::SPACING_XL, Theme::SPACING_XL);
    
    QLabel* title = createStyledLabel("Understanding: " + QString::fromStdString(concept),
                                      Theme::FONT_XXL, Theme::PRIMARY_800, Theme::WEIGHT_BOLD);
    layout->addWidget(title);
    
    QTextEdit* text = new QTextEdit();
    text->setPlainText(QString::fromStdString(explanation));
    text->setReadOnly(true);
    text->setStyleSheet(QString(
        "QTextEdit { "
        "  font-family: %1; "
        "  font-size: %2px; "
        "  background: %3; "
        "  color: %4; "
        "  border: 1px solid %5; "
        "  border-radius: %6px; "
        "  padding: %7px; "
        "  line-height: 1.6; "
        "}"
    ).arg(Theme::FONT_FAMILY).arg(Theme::FONT_MD).arg(Theme::GRAY_50)
     .arg(Theme::GRAY_900).arg(Theme::GRAY_300).arg(Theme::RADIUS_MD)
     .arg(Theme::SPACING_MD));
    layout->addWidget(text);
    
    QPushButton* closeBtn = createStyledButton("Got it!", Theme::PRIMARY_500, Theme::PRIMARY_600);
    closeBtn->setMinimumHeight(44);
    connect(closeBtn, &QPushButton::clicked, dialog, &QDialog::accept);
    layout->addWidget(closeBtn);
    
    dialog->exec();
}

// ============================================================================
// TUTORIAL METHODS
// ============================================================================

void FailFirstUI::showTutorial() {
    currentTutorialStep = 0;
    tutorialTitle->setText(tutorialTitles[0]);
    tutorialContent->setText(tutorialSteps[0]);
    tutorialProgress->setValue(0);
    tutorialPrevButton->setEnabled(false);
    tutorialNextButton->setVisible(true);
    startButton->setVisible(false);
    switchToScreen(tutorialWidget);
}

void FailFirstUI::nextTutorialStep() {
    if (currentTutorialStep < tutorialSteps.size() - 1) {
        currentTutorialStep++;
        tutorialTitle->setText(tutorialTitles[currentTutorialStep]);
        tutorialContent->setText(tutorialSteps[currentTutorialStep]);
        tutorialProgress->setValue(currentTutorialStep);
        
        // Gamification: Award 5 points per step
        progressTracker->addPoints(5);
        updateUserDisplay(); // Update XP
        
        tutorialPrevButton->setEnabled(true);
        
        if (currentTutorialStep == tutorialSteps.size() - 1) {
            tutorialNextButton->setVisible(false);
            startButton->setVisible(true);
        }
    }
}

void FailFirstUI::previousTutorialStep() {
    if (currentTutorialStep > 0) {
        currentTutorialStep--;
        tutorialTitle->setText(tutorialTitles[currentTutorialStep]);
        tutorialContent->setText(tutorialSteps[currentTutorialStep]);
        tutorialProgress->setValue(currentTutorialStep);
        
        tutorialNextButton->setVisible(true);
        startButton->setVisible(false);
        
        if (currentTutorialStep == 0) {
            tutorialPrevButton->setEnabled(false);
        }
    }
}

// ============================================================================
// MAIN APP METHODS
// ============================================================================

void FailFirstUI::loadCurrentChallenge() {
    Challenge current = challengeEngine->getCurrentChallenge();
    
    if (current.question.empty()) {
        questionLabel->setText("❌ Unable to load challenge data.");
        buggyCodeDisplay->setPlainText("// Error: No challenge data found.\n// Please check that the data/ directory exists and contains challenge files.");
        studentCodeEditor->clear();
        studentCodeEditor->setEnabled(false);
        checkButton->setEnabled(false);
        nextButton->setEnabled(false);
        hintSystem->reset();
        feedbackLabel->setText("Please ensure the application is installed correctly.");
        feedbackLabel->setStyleSheet(Theme::createAlertStyle(Theme::ERROR_BG, Theme::ERROR_TEXT, Theme::ERROR_BORDER));
        return;
    }
    
    questionLabel->setText("❓ " + QString::fromStdString(current.question));
    buggyCodeDisplay->setPlainText(QString::fromStdString(current.buggyCode));
    studentCodeEditor->clear();
    studentCodeEditor->setPlaceholderText("Type your corrected code here...");
    
    hintSystem->reset();
    hintSystem->setHints(current.hint1, current.hint2);
    
    feedbackLabel->setText("");
    feedbackLabel->setStyleSheet("");
    hintLabel->setText("");
    
    nextButton->setEnabled(false);
    checkButton->setEnabled(true);
    studentCodeEditor->setEnabled(true);
    studentCodeEditor->setFocus();
}

void FailFirstUI::updateProgressDisplay() {
    int totalSolved = progressTracker->getTotalSolved();
    int totalChallenges = challengeEngine->getTotalChallenges();
    int currentIndex = challengeEngine->getCurrentChallengeIndex() + 1;
    
    progressLabel->setText(QString("📊 Progress: %1/%2 completed | Current: Challenge %3/%4")
                          .arg(totalSolved)
                          .arg(totalChallenges)
                          .arg(currentIndex)
                          .arg(totalChallenges));
}

void FailFirstUI::checkSolution() {
    QString studentCode = studentCodeEditor->toPlainText();
    Challenge current = challengeEngine->getCurrentChallenge();
    
    hintSystem->incrementAttempts();
    
    bool isCorrect = Validator::compareCode(studentCode.toStdString(), current.solution);
    
    if (isCorrect) {
        feedbackLabel->setText("✅ Correct! Well done!");
        feedbackLabel->setStyleSheet(Theme::createAlertStyle(
            Theme::SUCCESS_BG, Theme::SUCCESS_TEXT, Theme::SUCCESS_BORDER));
        
        progressTracker->recordAttempt(
            challengeEngine->getCurrentChallengeIndex(),
            current.concept,
            hintSystem->getAttempts(),
            true
        );
        
        // Gamification: Award 15 points
        progressTracker->addPoints(15);
        updateUserDisplay(); // Update XP
        
        showConceptExplanation(current.concept);
        
        nextButton->setEnabled(true);
        checkButton->setEnabled(false);
        studentCodeEditor->setEnabled(false);
        
        updateProgressDisplay();
        
        if (!challengeEngine->hasMoreChallenges()) {
            QMessageBox msgBox(this);
            msgBox.setWindowTitle("Congratulations!");
            msgBox.setText("You have completed all challenges!\\n\\nTotal attempts: " + 
                          QString::number(progressTracker->getTotalAttempts()));
            msgBox.setIcon(QMessageBox::Information);
            msgBox.setStyleSheet(QString(
                "QMessageBox { background: %1; } "
                "QPushButton { %2 }"
            ).arg(Theme::WHITE).arg(Theme::createButtonStyle()));
            msgBox.exec();
        }
    } else {
        feedbackLabel->setText("❌ Try again. Keep debugging!");
        feedbackLabel->setStyleSheet(Theme::createAlertStyle(
            Theme::ERROR_BG, Theme::ERROR_TEXT, Theme::ERROR_BORDER));
        
        if (hintSystem->shouldShowHint1() || hintSystem->shouldShowHint2()) {
            hintLabel->setText("💡 Hint: " + QString::fromStdString(hintSystem->getCurrentHint()));
        }
    }
}

void FailFirstUI::nextChallenge() {
    if (challengeEngine->nextChallenge()) {
        loadCurrentChallenge();
        updateProgressDisplay();
    } else {
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("Completed");
        msgBox.setText("You have completed all available challenges!");
        msgBox.setIcon(QMessageBox::Information);
        msgBox.setStyleSheet(QString(
            "QMessageBox { background: %1; } "
            "QPushButton { %2 }"
        ).arg(Theme::WHITE).arg(Theme::createButtonStyle()));
        msgBox.exec();
    }
}

void FailFirstUI::resetChallenge() {
    loadCurrentChallenge();
}

// ============================================================================
// CREDITS METHODS
// ============================================================================

void FailFirstUI::showCredits() {
    switchToScreen(creditsWidget);
}

QPushButton* FailFirstUI::createSidebarButton(const QString& text, const QIcon& icon, bool isActive) {
    QPushButton* btn = new QPushButton(text);
    btn->setIcon(icon);
    btn->setIconSize(QSize(20, 20));
    btn->setCursor(Qt::PointingHandCursor);
    btn->setStyleSheet(Theme::createSidebarButtonStyle(isActive));
    return btn;
}

// Required for Qt MOC
#include "UI.moc"
QPushButton* FailFirstUI::createSidebarButton(const QString& text, const QString& icon, bool isActive) {
    QPushButton* btn = new QPushButton(icon + "  " + text);
    btn->setCursor(Qt::PointingHandCursor);
    btn->setStyleSheet(Theme::createSidebarButtonStyle(isActive));
    return btn;
}

// Helper for Sidebar Buttons
void FailFirstUI::setupLanguageTutorials() {
    // Python
    languageTutorials["python"] << "Python Basics: Variables 🐍\n\nVariables are like boxes. No need to declare types!\n\nx = 10\nname = 'Aayush'\n\nEasy peasy."
                                << "Python Basics: Indentation 📐\n\nPython uses whitespace (tabs/spaces) to define blocks.\n\nif True:\n    print('This works')\n\nGet the spacing right or fail!"
                                << "Python Basics: Lists 📜\n\nLists hold stuff.\n\nitems = [1, 2, 'apple']\nprint(items[0]) # Prints 1\n\nZero-indexed, always.";
                                
    // C++
    languageTutorials["cpp"] << "C++ Basics: Types ⚙️\n\nYou MUST say what type a variable is.\n\nint x = 10;\nstring name = \"Aayush\";\n\nDon't forget the semicolon ;"
                             << "C++ Basics: Functions 🔧\n\nvoid doStuff() {\n  // code here\n}\n\nMain() is where it all starts."
                             << "C++ Basics: Pointers 👉\n\n*ptr holds an address.\n&x gives you the address.\n\nDon't segfault!";
                             
    // Add default for others
    QStringList defaults;
    defaults << "Basics: Syntax\n\nEvery language has syntax. Learn it, love it."
             << "Basics: Logic\n\nIf this, then that. Loops repeat stuff.\n\nThat's mostly it.";
             
    languageTutorials["javascript"] = defaults;
    languageTutorials["java"] = defaults;
    languageTutorials["csharp"] = defaults;
    languageTutorials["go"] = defaults;
    languageTutorials["rust"] = defaults;
    languageTutorials["swift"] = defaults;
}

void FailFirstUI::startLanguageTutorial(const std::string& language) {
    pendingLanguageSelection = language;
    
    // Load specific steps
    if (languageTutorials.find(language) != languageTutorials.end()) {
        tutorialSteps = languageTutorials[language];
        
        // Generate titles
        tutorialTitles.clear();
        for(int i=0; i<tutorialSteps.size(); i++) {
             tutorialTitles << QString("Level %1").arg(i+1);
        }
    }
    
    showTutorial();
}

void FailFirstUI::setupSplashScreen() {
    splashWidget = new QWidget();
    splashWidget->setStyleSheet(QString("QWidget { background: %1; }").arg(Theme::WHITE));
    QVBoxLayout* layout = new QVBoxLayout(splashWidget);
    
    // Logo in splash
    QLabel* splashLogo = new QLabel();
    QPixmap pix("fail_first.jpg");
    if (!pix.isNull()) {
        splashLogo->setPixmap(pix.scaled(200, 200, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
    splashLogo->setAlignment(Qt::AlignCenter);
    
    splashLabel = createStyledLabel("Welcome Programmer", 48, Theme::PRIMARY_900, Theme::WEIGHT_BOLD);
    splashLabel->setAlignment(Qt::AlignCenter);
    
    // Set initial opacity to 0 for animation
    QGraphicsOpacityEffect* effectLabel = new QGraphicsOpacityEffect(splashLabel);
    splashLabel->setGraphicsEffect(effectLabel);
    effectLabel->setOpacity(0.0);

    QGraphicsOpacityEffect* effectLogo = new QGraphicsOpacityEffect(splashLogo);
    splashLogo->setGraphicsEffect(effectLogo);
    effectLogo->setOpacity(0.0);
    
    layout->addStretch();
    layout->addWidget(splashLogo);
    layout->addSpacing(Theme::SPACING_XL);
    layout->addWidget(splashLabel);
    layout->addStretch();
    
    stackedWidget->addWidget(splashWidget);
}

void FailFirstUI::switchToScreen(QWidget* screen) {
    if (!screen || stackedWidget->currentWidget() == screen) return;
    
    QWidget* current = stackedWidget->currentWidget();
    
    // Check if we are already animating with an effect
    if (current && current->graphicsEffect()) {
        // Just switch if there's an effect already to prevent Painter crashes
        stackedWidget->setCurrentWidget(screen);
        return;
    }
    
    // Fade Out current
    if (current) {
        QGraphicsOpacityEffect* fadeOutEffect = new QGraphicsOpacityEffect(current);
        current->setGraphicsEffect(fadeOutEffect);
        QPropertyAnimation* fadeOutAnim = new QPropertyAnimation(fadeOutEffect, "opacity");
        fadeOutAnim->setDuration(300);
        fadeOutAnim->setStartValue(1.0);
        fadeOutAnim->setEndValue(0.0);
        fadeOutAnim->setEasingCurve(QEasingCurve::OutCubic);
        
        connect(fadeOutAnim, &QPropertyAnimation::finished, [this, screen, current]() {
            current->setGraphicsEffect(nullptr);
            stackedWidget->setCurrentWidget(screen);
            
            // Fade In new
            QGraphicsOpacityEffect* fadeInEffect = new QGraphicsOpacityEffect(screen);
            screen->setGraphicsEffect(fadeInEffect);
            QPropertyAnimation* fadeInAnim = new QPropertyAnimation(fadeInEffect, "opacity");
            fadeInAnim->setDuration(300);
            fadeInAnim->setStartValue(0.0);
            fadeInAnim->setEndValue(1.0);
            fadeInAnim->setEasingCurve(QEasingCurve::InCubic);
            
            connect(fadeInAnim, &QPropertyAnimation::finished, [screen]() {
                screen->setGraphicsEffect(nullptr);
            });
            fadeInAnim->start(QAbstractAnimation::DeleteWhenStopped);
        });
        fadeOutAnim->start(QAbstractAnimation::DeleteWhenStopped);
    } else {
        stackedWidget->setCurrentWidget(screen);
    }
}
