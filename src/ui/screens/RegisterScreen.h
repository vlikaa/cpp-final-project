#ifndef FINANCE_TRACKER_REGISTERSCREEN_H
#define FINANCE_TRACKER_REGISTERSCREEN_H


#include "../../exceptions/IdAlreadyExistsException.h"
#include "../../exceptions/UserAlreadyExistsException.h"
#include "ftxui/component/component.hpp"
#include "ftxui/component/component_base.hpp"

inline ftxui::Component CreateRegisterScreen(AuthService &authService, const std::function<void()> &onSuccess,
                                             const std::function<void()> &onBack) {
  using namespace ftxui;

  const auto username = std::make_shared<std::string>();
  const auto password = std::make_shared<std::string>();
  const auto statusMessage = std::make_shared<std::string>();

  Component noFocus = Renderer([] { return emptyElement(); });
  Component usernameInput = Input(username.get(), "username");

  InputOption passwordOption;
  passwordOption.password = true;
  Component passwordInput = Input(password.get(), "password", passwordOption);

  Component registerButton = Button("sing up", [=, &authService] {
    if (username->empty() || password->empty()) {
      *statusMessage = "All fields are required";
    } else {
      try {
        authService.registerUser(*username, *password);
        username->clear();
        password->clear();
        statusMessage->clear();
        onSuccess();
      } catch (const IdAlreadyExistsException &) {
        *statusMessage = "ID generation failed";
      } catch (const UserAlreadyExistsException &) {
        *statusMessage = std::format("User {} already exists", *username);
      }
    }
  }, CenteredButtonOption());

  Component backButton = Button("←", [=] {
    username->clear();
    password->clear();
    statusMessage->clear();
    onBack();
  }, CenteredButtonOption());


  const Component container = Container::Vertical({
    noFocus,
    backButton,
    usernameInput,
    passwordInput,
    registerButton
  });

  return Renderer(container, [=] {
    return vbox({
             text("Sign Up") | bold | center,
             separator(),
             backButton->Render() | bold | size(WIDTH, LESS_THAN, 4) | size(HEIGHT, LESS_THAN, 3),
             usernameInput->Render() | border | size(WIDTH, GREATER_THAN, 50) | center,
             passwordInput->Render() | border | size(WIDTH, GREATER_THAN, 50) | center,
             registerButton->Render() | size(WIDTH, GREATER_THAN, 50) | center,
             text(*statusMessage) | color(Color::Red) | center,
           }) | center;
  });
}


#endif
