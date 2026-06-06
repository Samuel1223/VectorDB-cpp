#include "vectordb/store.hpp"

#include <stdexcept>

namespace vectordb {

namespace {
[[noreturn]] void not_implemented() { throw std::logic_error("not implemented"); }
}  // namespace

VectorStore::VectorStore(const std::string& metric) : metric_(metric) {
  if (metric != "cosine" && metric != "euclidean") {
    throw std::invalid_argument("metric must be \"cosine\" or \"euclidean\"");
  }
}

std::string VectorStore::create(const std::vector<double>&, const Value&,
                                const std::optional<std::string>&) { not_implemented(); }
Record VectorStore::read(const std::string&) const { not_implemented(); }
Record VectorStore::update(const std::string&, const std::optional<std::vector<double>>&,
                           const std::optional<Value>&) { not_implemented(); }
void VectorStore::remove(const std::string&) { not_implemented(); }
std::vector<SearchResult> VectorStore::search(const std::vector<double>&, int,
                                              const std::optional<Value>&) const { not_implemented(); }
int VectorStore::count() const { not_implemented(); }
std::size_t VectorStore::size() const { not_implemented(); }
bool VectorStore::contains(const std::string&) const { not_implemented(); }
StoreData VectorStore::to_dict() const { not_implemented(); }
VectorStore VectorStore::from_dict(const StoreData&) { not_implemented(); }

}  // namespace vectordb
