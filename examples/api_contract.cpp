#include <json_schema/json_schema.hpp>
#include <iostream>

using json = nlohmann::json;

int main()
{
  // Example: API contract validation
  json user_schema = {
      {"type", "object"},
      {"required", {"id", "email"}},
      {"properties", {{"id", {{"type", "integer"}, {"minimum", 1}}}, {"email", {{"type", "string"}, {"minLength", 5}}}, {"active", {{"type", "boolean"}}}}}};

  json request = {
      {"id", 42},
      {"email", "user@example.com"},
      {"active", true}};

  auto errors = json_schema::validate(user_schema, request);

  if (errors.empty())
    std::cout << "API request valid\n";
  else
    std::cout << "API request invalid\n";
}
