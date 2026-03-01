# json_schema

Minimal JSON Schema subset validator for modern C++.

`json_schema` provides a deterministic, lightweight validator designed for API payload contracts and structured input validation.

Supported keywords:

- `type`
- `properties`
- `required`
- `minLength`
- `maxLength`
- `minimum`
- `maximum`

Header-only. No runtime state.

## Download

https://vixcpp.com/registry/pkg/gaspardkirira/json_schema

## Why json_schema?

API contracts matter.

Every backend eventually needs:

- Request validation
- Response validation
- Contract enforcement
- Input sanitization
- Defensive payload checks

Most C++ projects either:

- Skip validation
- Reimplement ad-hoc checks
- Pull heavy dependencies
- Mix validation logic with business logic

This library provides:

- Deterministic validation
- Clear error reporting
- No reflection tricks
- No macros
- No hidden allocations
- Simple JSON Schema subset
- Clean integration with modern CMake

Just explicit contract validation.

## Installation

### Using Vix Registry

```bash
vix add gaspardkirira/json_schema
vix deps
```

### Manual

```bash
git clone https://github.com/GaspardKirira/json_schema.git
```

Add the `include/` directory to your project.

### Dependency

This library depends on:

- C++17 or newer
- `nlohmann::json` (header-only)

It uses:

- `nlohmann_json::nlohmann_json`

## CMake integration

If `nlohmann_json` is installed:

```cmake
find_package(nlohmann_json REQUIRED)
target_link_libraries(your_target PRIVATE json_schema::json_schema)
```

If not installed, the project automatically fetches it via `FetchContent`.

No manual include path needed.

## Quick example

```cpp
#include <json_schema/json_schema.hpp>
#include <iostream>

using json = nlohmann::json;

int main()
{
    json schema = {
        {"type", "object"},
        {"required", {"name", "age"}},
        {"properties", {
            {"name", {
                {"type", "string"},
                {"minLength", 2}
            }},
            {"age", {
                {"type", "integer"},
                {"minimum", 0}
            }}
        }}
    };

    json payload = {
        {"name", "Gaspard"},
        {"age", 25}
    };

    auto errors = json_schema::validate(schema, payload);

    if (errors.empty())
        std::cout << "Valid payload\n";
}
```

## Error handling

Validation returns structured errors:

```cpp
struct ValidationError
{
    std::string path;
    std::string message;
};
```

Example outputs:

- `/age -> minimum violated`
- `/name -> minLength violated`

You can also use:

- `json_schema::validate_or_throw(schema, data);`

Which throws on the first error.

## Supported schema subset

| Keyword      | Supported |
|------------|-----------|
| `type`      | object, string, number, integer, boolean |
| `properties`| yes |
| `required`  | yes |
| `minLength` | yes |
| `maxLength` | yes |
| `minimum`   | yes |
| `maximum`   | yes |

Not supported (by design):

- `oneOf`
- `anyOf`
- `allOf`
- `pattern`
- `enum`
- array `items`
- `additionalProperties`
- advanced draft features

This library focuses on practical API validation, not full Draft compliance.

## Complexity

Let:

- `N` = number of JSON fields
- `D` = nesting depth

Validation complexity: **O(N)**.

No dynamic schema compilation.
No runtime graph building.
Deterministic behavior.

## Design principles

- Explicit validation
- Deterministic runtime
- Minimal surface area
- No macro magic
- Header-only simplicity
- Practical API contract enforcement

If you need full JSON Schema Draft 2020-12 compliance, use a dedicated complete validator.

This library targets real-world backend validation.

## Tests

Run:

```bash
vix build
vix test
```

Tests verify:

- Required fields
- Type enforcement
- String constraints
- Numeric constraints
- Nested property validation
- Error path correctness
- CMake dependency resolution

## License

MIT License\
Copyright (c) Gaspard Kirira

