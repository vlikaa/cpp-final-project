cmake_minimum_required(VERSION 3.24)
project(finance_tracker)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(json
        URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
)

FetchContent_Declare(ftxui
        GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI
        GIT_TAG v7.0.3
)

FetchContent_MakeAvailable(json ftxui)

add_executable(finance_tracker src/main.cpp
        src/models/User.cpp
        src/models/User.h
        src/managers/UserManager.cpp
        src/managers/UserManager.h
        src/utils/IdGenerator.cpp
        src/utils/IdGenerator.h
        src/models/Transaction.cpp
        src/models/Transaction.h
        src/models/Category.cpp
        src/models/Category.h
        src/models/Currency.cpp
        src/models/Currency.h
        src/managers/TransactionManager.cpp
        src/managers/TransactionManager.h
        src/managers/CategoryManager.cpp
        src/managers/CategoryManager.h
        src/managers/CurrencyManager.cpp
        src/managers/CurrencyManager.h
        src/enums/TransactionType.h
        src/utils/FileStorage.h
        src/services/Application.cpp
        src/services/Application.h
        src/structures/AppData.h
        src/data/DefaultData.cpp
        src/data/DefaultData.h
        src/third_party/picosha2.h
        src/utils/PasswordHasher.cpp
        src/utils/PasswordHasher.h
        src/services/AuthService.cpp
        src/services/AuthService.h
        src/ui/ConsoleUI.cpp
        src/ui/ConsoleUI.h
        src/ui/screens/GreetScreen.h
        src/ui/screens/LoginScreen.h
        src/ui/screens/RegisterScreen.h
        src/exceptions/UserAlreadyExistsException.h
        src/exceptions/IdAlreadyExistsException.h
        src/ui/screens/ButtonStyle.h
        src/enums/UserRole.h
        src/enums/Screens.h
        src/ui/screens/MainScreen.h
        src/services/TransactionService.cpp
        src/services/TransactionService.h
        src/dto/TransactionDTO.h
        src/ui/tabs/TransactionTab.h
        src/ui/tabs/SettingsTab.h
        src/services/CategoryService.cpp
        src/services/CategoryService.h
        src/dto/CategoryDTO.h
        src/services/CurrencyService.cpp
        src/services/CurrencyService.h
        src/exceptions/NotAuthenticatedException.h
        src/ui/tabs/ManageCategoriesView.h
        src/exceptions/CategoryInUseException.h
)

target_link_libraries(finance_tracker PRIVATE
        nlohmann_json::nlohmann_json
        ftxui::screen
        ftxui::dom
        ftxui::component
)
