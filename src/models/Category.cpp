#include "Category.h"

#include <utility>

Category::Category(std::string id, std::string name)
  : m_id(std::move(id)), m_name(std::move(name)) {
}

void Category::setId(std::string id) {
  m_id = std::move(id);
}

void Category::setName(std::string name) {
  m_name = std::move(name);
}

const std::string &Category::getId() const {
  return m_id;
}

const std::string &Category::getName() const {
  return m_name;
}
