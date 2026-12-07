#ifndef FINANCE_TRACKER_BUTTONSTYLE_H
#define FINANCE_TRACKER_BUTTONSTYLE_H
#include "ftxui/component/component_options.hpp"


inline ftxui::ButtonOption CenteredButtonOption() {
  using namespace ftxui;

  ButtonOption option;
  option.transform = [](const EntryState &s) {
    auto element = text(s.label) | hcenter | border;
    if (s.focused) {
      element |= inverted;
    }
    return element;
  };
  return option;
}


#endif
