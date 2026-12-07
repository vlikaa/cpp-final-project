#ifndef FINANCE_TRACKER_CATEGORYMANAGER_H
#define FINANCE_TRACKER_CATEGORYMANAGER_H

#include <vector>

#include "../models/Category.h"

class CategoryManager {
public:
  CategoryManager() = default;

  explicit CategoryManager(std::vector<Category> categories);

  void add(const Category &category);

  [[nodiscard]] const Category *getById(const std::string &id) const;

  [[nodiscard]] const Category *getByName(const std::string &name) const;

  [[nodiscard]] const std::vector<Category> &getAll() const;

  void updateById(const std::string &id, const Category &category);

  bool removeById(const std::string &id);

private:
  std::vector<Category> m_categories;
};


#endif
