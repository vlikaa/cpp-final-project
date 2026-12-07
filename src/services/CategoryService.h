#ifndef FINANCE_TRACKER_CATEGORYSERVICE_H
#define FINANCE_TRACKER_CATEGORYSERVICE_H


#include "../managers/CategoryManager.h"
#include "../managers/TransactionManager.h"
#include "../dto/CategoryDTO.h"

class CategoryService {
public:
  CategoryService(CategoryManager &manager, const TransactionManager &transactionManager);

  [[nodiscard]] std::vector<CategoryDTO> getCategories() const;

  [[nodiscard]] std::vector<std::string> getCategoriesName() const;

  void addCategory(const std::string &name) const;

  void removeCategory(const std::string &name) const;

private:
  CategoryManager &m_categoryManager;
  const TransactionManager &m_transactionManager;
};


#endif
