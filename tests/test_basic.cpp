#include <json_schema/json_schema.hpp>
#include <cassert>
#include <iostream>

using json = nlohmann::json;

int main()
{
  json schema = {
      {"type", "object"},
      {"required", {"name", "age"}},
      {"properties", {{"name", {{"type", "string"}, {"minLength", 2}}}, {"age", {{"type", "integer"}, {"minimum", 0}}}}}};

  json valid_payload = {
      {"name", "Gaspard"},
      {"age", 25}};

  json invalid_payload = {
      {"name", "A"},
      {"age", -5}};

  // valid
  auto errors1 = json_schema::validate(schema, valid_payload);
  assert(errors1.empty());

  // invalid
  auto errors2 = json_schema::validate(schema, invalid_payload);
  assert(!errors2.empty());

  std::cout << "[json_schema] tests passed\n";
  return 0;
}
