#include "vectordb/distances.hpp"

#include <cmath>
#include <stdexcept>

namespace vectordb {

double cosine_similarity(const std::vector<double>& a, const std::vector<double>& b) {
  if (a.size() != b.size()) throw std::invalid_argument("cosine_similarity: length mismatch");
  if (a.empty()) throw std::invalid_argument("cosine_similarity: empty vector");
  double dot = 0.0, na = 0.0, nb = 0.0;
  for (std::size_t i = 0; i < a.size(); ++i) { dot += a[i]*b[i]; na += a[i]*a[i]; nb += b[i]*b[i]; }
  if (na == 0.0 || nb == 0.0) throw std::invalid_argument("cosine_similarity: zero magnitude");
  return dot / (std::sqrt(na) * std::sqrt(nb));
}

double euclidean_distance(const std::vector<double>& a, const std::vector<double>& b) {
  if (a.size() != b.size()) throw std::invalid_argument("euclidean_distance: length mismatch");
  if (a.empty()) throw std::invalid_argument("euclidean_distance: empty vector");
  double sum = 0.0;
  for (std::size_t i = 0; i < a.size(); ++i) { const double d = a[i]-b[i]; sum += d*d; }
  return std::sqrt(sum);
}

}  // namespace vectordb
