#ifndef FINANCE_TRACKER_GREETSCREEN_H
#define FINANCE_TRACKER_GREETSCREEN_H


#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>

#include "ButtonStyle.h"

inline ftxui::Component CreateGreetScreen(const std::function<void()> &onLogin, const std::function<void()> &onRegister,
                                          const std::function<void()> &onQuit) {
  using namespace ftxui;

  Component noFocus = Renderer([] { return emptyElement(); });
  Component loginButton = Button("Sign in", onLogin, CenteredButtonOption());
  Component registerButton = Button("Sign up", onRegister, CenteredButtonOption());
  Component quitButton = Button("Quit", onQuit, CenteredButtonOption());

  const Component container = Container::Vertical({
    noFocus,
    loginButton,
    registerButton,
    quitButton
  });

  return Renderer(container, [=] {
    return vbox({
             loginButton->Render() | size(WIDTH, GREATER_THAN, 25),
             registerButton->Render() | size(WIDTH, GREATER_THAN, 25),
             quitButton->Render() | size(WIDTH, GREATER_THAN, 25),
           }) | center;
  });
}


#endif
