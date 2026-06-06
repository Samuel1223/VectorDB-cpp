#pragma once

#include <cstddef>
#include <map>
#include <optional>
#include <string>
#include <vector>

#include "vectordb/value.hpp"

namespace vectordb {

struct Record {
  std::string id;
  std::vector<double> vector;
  Value metadata;  // always Kind::Object
};

struct SearchResult {
  std::string id;
  double score;
  std::vector<double> vector;
  Value metadata;  // always Kind::Object
};

struct StoreData {
  std::string metric;
  std::vector<Record> records;
};

class VectorStore {
 public:
  explicit VectorStore(const std::string& metric = "cosine");

  std::string create(const std::vector<double>& vector,
                     const Value& metadata = Value::null(),
                     const std::optional<std::string>& id = std::nullopt);

  Record read(const std::string& id) const;

  Record update(const std::string& id,
                const std::optional<std::vector<double>>& vector = std::nullopt,
                const std::optional<Value>& metadata = std::nullopt);

  void remove(const std::string& id);

  std::vector<SearchResult> search(const std::vector<double>& query,
                                   int k = 5,
                                   const std::optional<Value>& filter = std::nullopt) const;

  int count() const;
  std::size_t size() const;
  bool contains(const std::string& id) const;

  StoreData to_dict() const;
  static VectorStore from_dict(const StoreData& data);

  const std::string& metric() const { return metric_; }

 private:
  std::string metric_;
  std::map<std::string, Record> records_;
  int dimension_ = -1;
  long long id_counter_ = 0;
};

}  // namespace vectordb
