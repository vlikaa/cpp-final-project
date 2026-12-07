#include "ConsoleUI.h"

#include "../enums/Screens.h"
#include "ftxui/component/component.hpp"
#include "ftxui/component/screen_interactive.hpp"
#include "../services/Application.h"
#include "screens/GreetScreen.h"
#include "screens/LoginScreen.h"
#include "screens/MainScreen.h"
#include "screens/RegisterScreen.h"
#include "screens/ButtonStyle.h"

using namespace ftxui;

ConsoleUI::ConsoleUI(TransactionService &transactionService, AuthService &authService,
                     CategoryService &categoryService, CurrencyService &currencyService)
  : m_transactionService(transactionService), m_authService(authService),
    m_categoryService(categoryService), m_currencyService(currencyService) {
}

void ConsoleUI::run() const {
  auto screen = ScreenInteractive::Fullscreen();
  int activeScreen;
  auto goTo = [&](Screens s) { activeScreen = static_cast<int>(s); };
  goTo(Screens::Greet);

  Component greetScreen = CreateGreetScreen(
    [&] { goTo(Screens::Login); },
    [&] { goTo(Screens::Register); },
    screen.ExitLoopClosure()
  );

  Component loginScreen = CreateLoginScreen(
    m_authService,
    [&] {
      const auto &user = m_authService.getCurrentUser();
      goTo(Screens::Main);
    },
    [&] { goTo(Screens::Greet); }
  );

  Component registerScreen = CreateRegisterScreen(
    m_authService,
    [&] { activeScreen = 1; },
    [&] { activeScreen = 0; }
  );

  Component mainScreen = CreateMainScreen(m_transactionService, m_categoryService, m_currencyService, m_authService,
                                          [goTo] { goTo(Screens::Greet); },
                                          screen.ExitLoopClosure());


  const auto rootContainer = Container::Tab({
                                              greetScreen,
                                              loginScreen,
                                              registerScreen,
                                              mainScreen
                                            }, &activeScreen);

  const auto app = Renderer(rootContainer, [=] {
    return vbox({
             text("Finance Tracker") | bold | color(Color::Green) | center,
             separator(),
             rootContainer->Render() | flex,
           }) | border;
  });

  screen.Loop(app);
}

bool ConsoleUI::recoveryOrExit() {
  using namespace ftxui;
  auto screen = ScreenInteractive::Fullscreen();
  auto choice = false;

  Component resetDataButton = Button("Reset data", [&] {
    choice = true;
    screen.Exit();
  }, CenteredButtonOption());

  Component quitButton = Button("Quit", screen.ExitLoopClosure(), CenteredButtonOption());

  const auto menuContainer = Container::Horizontal({
    resetDataButton,
    quitButton
  });

  const auto app = Renderer(menuContainer, [=] {
    return vbox({
             text("Error loading data from files.") | bold | color(Color::Red) | hcenter,
             text("Reset the files or correct them manually.") | bold | color(Color::Red) | hcenter,
             text(""),
             hbox({
               resetDataButton->Render() | size(WIDTH, EQUAL, 20),
               text("    "),
               quitButton->Render() | size(WIDTH, EQUAL, 20),
             }) | hcenter,
           }) | center;
  });

  screen.Loop(app);
  return choice;
}
