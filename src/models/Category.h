#ifndef FINANCE_TRACKER_CATEGORY_H
#define FINANCE_TRACKER_CATEGORY_H


#include <nlohmann/json.hpp>
#include <string>

class Category {
public:
  NLOHMANN_DEFINE_TYPE_INTRUSIVE(Category, m_id, m_name)

  Category() = default;

  Category(std::string id, std::string name);

  void setId(std::string id);

  void setName(std::string name);

  [[nodiscard]] const std::string &getId() const;

  [[nodiscard]] const std::string &getName() const;

private:
  std::string m_id;
  std::string m_name;
};

#endif
