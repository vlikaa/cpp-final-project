#ifndef FINANCE_TRACKER_FILESTORAGE_H
#define FINANCE_TRACKER_FILESTORAGE_H


#include <fstream>
#include <string>
#include <nlohmann/json.hpp>
#include <stdexcept>

class FileStorage {
public:
  template<typename T>
  static void save(const std::string &path, const T &data) {
    const nlohmann::json j = data;

    std::ofstream out(path);
    if (!out) {
      throw std::runtime_error("Cannot open " + path + " for writing");
    }

    out << j.dump(4) << '\n';
    if (!out) {
      throw std::runtime_error("Cannot write " + path);
    }
  }

  template<typename T>
  [[nodiscard]] static T load(const std::string &path) {
    std::ifstream in(path);
    if (!in) {
      throw std::runtime_error("Cannot open " + path);
    }

    return nlohmann::json::parse(in).get<T>();
  }
};


#endif
