#include "CategoryService.h"
#include "../utils/IdGenerator.h"
#include "../utils/FileStorage.h"
#include "../exceptions/CategoryInUseException.h"

CategoryService::CategoryService(CategoryManager &manager,
                                 const TransactionManager &transactionManager) : m_categoryManager(manager),
  m_transactionManager(transactionManager) {
}

std::vector<CategoryDTO> CategoryService::getCategories() const {
  std::vector<CategoryDTO> result;

  for (const auto &category: m_categoryManager.getAll()) {
    result.push_back(CategoryDTO(category.getName()));
  }

  return result;
}

std::vector<std::string> CategoryService::getCategoriesName() const {
  std::vector<std::string> result;

  for (const auto &category: m_categoryManager.getAll()) {
    result.push_back(category.getName());
  }

  return result;
}

void CategoryService::addCategory(const std::string &name) const {
  if (name.empty()) {
    throw std::invalid_argument("Category name cannot be empty");
  }
  m_categoryManager.add(Category(IdGenerator::generate(), name));

  FileStorage::save("../data/categories.json", m_categoryManager.getAll());
}

void CategoryService::removeCategory(const std::string &name) const {
  const Category *category = m_categoryManager.getByName(name);
  if (category == nullptr) {
    throw std::invalid_argument("Category not found");
  }

  const std::string id = category->getId();

  if (m_transactionManager.existsByCategoryId(id)) {
    throw CategoryInUseException(name);
  }

  m_categoryManager.removeById(id);
}
