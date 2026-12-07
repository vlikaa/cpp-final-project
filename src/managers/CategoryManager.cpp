#include "CategoryManager.h"

#include <stdexcept>

CategoryManager::CategoryManager(std::vector<Category> categories) : m_categories(std::move(categories)) {
}

void CategoryManager::add(const Category &category) {
  if (getByName(category.getName()) != nullptr) {
    throw std::runtime_error("Category already exists");
  }

  m_categories.push_back(category);
}

const Category *CategoryManager::getById(const std::string &id) const {
  for (const auto &c: m_categories) {
    if (c.getId() == id) {
      return &c;
    }
  }
  return nullptr;
}

const Category *CategoryManager::getByName(const std::string &name) const {
  for (const auto &c: m_categories) {
    if (c.getName() == name) {
      return &c;
    }
  }
  return nullptr;
}

const std::vector<Category> &CategoryManager::getAll() const {
  return m_categories;
}

void CategoryManager::updateById(const std::string &id, const Category &category) {
  for (auto &c: m_categories) {
    if (c.getId() == id) {
      c.setName(category.getName());
      break;
    }
  }
}

bool CategoryManager::removeById(const std::string &id) {
  for (auto it = m_categories.begin(); it != m_categories.end(); ++it) {
    if (it->getId() == id) {
      m_categories.erase(it);
      return true;
    }
  }
  return false;
}
