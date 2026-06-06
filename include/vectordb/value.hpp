#pragma once

#include <string>
#include <utility>
#include <vector>

namespace vectordb {

enum class Kind { Null, Bool, Int, Double, Str, List, Object };

struct Value {
  Kind kind = Kind::Null;
  bool bval = false;
  long long ival = 0;
  double dval = 0.0;
  std::string sval;
  std::vector<Value> items;                               // Kind::List
  std::vector<std::pair<std::string, Value>> entries;     // Kind::Object (insertion order)

  Value() = default;

  static Value null() { return Value{}; }
  static Value boolean(bool b) { Value v; v.kind = Kind::Bool; v.bval = b; return v; }
  static Value integer(long long i) { Value v; v.kind = Kind::Int; v.ival = i; return v; }
  static Value real(double d) { Value v; v.kind = Kind::Double; v.dval = d; return v; }
  static Value str(std::string s) { Value v; v.kind = Kind::Str; v.sval = std::move(s); return v; }
  static Value list(std::vector<Value> xs) { Value v; v.kind = Kind::List; v.items = std::move(xs); return v; }
  static Value object(std::vector<std::pair<std::string, Value>> kv = {}) {
    Value v; v.kind = Kind::Object; v.entries = std::move(kv); return v;
  }

  bool isNull() const { return kind == Kind::Null; }
  bool isNumber() const { return kind == Kind::Int || kind == Kind::Double; }
  double asNumber() const { return kind == Kind::Int ? static_cast<double>(ival) : dval; }

  const Value* find(const std::string& key) const {
    for (const auto& kv : entries) if (kv.first == key) return &kv.second;
    return nullptr;
  }
  bool has(const std::string& key) const { return find(key) != nullptr; }
  void set(const std::string& key, Value v) {
    for (auto& kv : entries) if (kv.first == key) { kv.second = std::move(v); return; }
    entries.emplace_back(key, std::move(v));
  }
  void erase(const std::string& key) {
    for (auto it = entries.begin(); it != entries.end(); ++it)
      if (it->first == key) { entries.erase(it); return; }
  }

  bool operator==(const Value& o) const {
    if (isNumber() && o.isNumber()) return asNumber() == o.asNumber();
    if (kind != o.kind) return false;
    switch (kind) {
      case Kind::Null: return true;
      case Kind::Bool: return bval == o.bval;
      case Kind::Str: return sval == o.sval;
      case Kind::List: {
        if (items.size() != o.items.size()) return false;
        for (std::size_t i = 0; i < items.size(); ++i) if (!(items[i] == o.items[i])) return false;
        return true;
      }
      case Kind::Object: {
        if (entries.size() != o.entries.size()) return false;
        for (const auto& kv : entries) {
          const Value* other = o.find(kv.first);
          if (other == nullptr || !(kv.second == *other)) return false;
        }
        return true;
      }
      default: return false;
    }
  }
  bool operator!=(const Value& o) const { return !(*this == o); }
};

}  // namespace vectordb
