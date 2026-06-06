#pragma once

#include <vector>

namespace vectordb {

double cosine_similarity(const std::vector<double>& a, const std::vector<double>& b);
double euclidean_distance(const std::vector<double>& a, const std::vector<double>& b);

}  // namespace vectordb
