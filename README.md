# Drogon Audit Log Plugin

A standalone [Drogon](https://drogon.org) plugin to provide database-backed audit logging for your applications.

## Features
- **Asynchronous Logging**: Non-blocking database inserts using Drogon's ORM.
- **PostgreSQL Optimized**: Uses native `UUID` and `JSONB` types for performance and flexibility.
- **Configurable**: Choose which database client to use via the plugin configuration.

## Database Schema

Before using the plugin, ensure the following table exists in your PostgreSQL database:

```sql
CREATE TABLE IF NOT EXISTS audit_logs (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    user_id UUID REFERENCES users(id) ON DELETE SET NULL,
    action VARCHAR(100) NOT NULL,
    ip_address VARCHAR(45),
    details JSONB DEFAULT '{}'::jsonb,
    created_at TIMESTAMP WITH TIME ZONE NOT NULL DEFAULT CURRENT_TIMESTAMP
);
```

## Prerequisites
- C++20/23 Compiler
- CMake 3.28+
- Conan 2.x
- PostgreSQL (with `pgcrypto` or `uuid-ossp` enabled for `gen_random_uuid()`)

## Build Instructions

1. **Install Dependencies**:
   ```bash
   conan install . --output-folder=build --build=missing -s build_type=Release
   ```

2. **Configure and Build**:
   ```bash
   cmake --preset conan-release
   cmake --build --preset conan-release
   ```

## Integration into an existing Drogon project (e.g., `drogon_auth`)

To use this plugin in your main application, follow these steps:

### 1. Add to Build System

#### Option A: Subdirectory (Local)
If the plugin is located in a subdirectory of your main project:

```cmake
add_subdirectory(drogon_audit_plugin)
target_link_libraries(${PROJECT_NAME} PRIVATE drogon_audit_plugin::drogon_audit_plugin)
```

#### Option B: FetchContent (Remote)
To integrate the plugin directly from GitHub without manual downloading:

```cmake
include(FetchContent)

FetchContent_Declare(
    drogon_audit_plugin
    GIT_REPOSITORY https://github.com/Zheng-Bote/drogon_audit_plugin.git
    GIT_TAG        main # or a specific commit/tag
)

FetchContent_MakeAvailable(drogon_audit_plugin)

# Link to your application
target_link_libraries(${PROJECT_NAME} PRIVATE drogon_audit_plugin::drogon_audit_plugin)
```

### 2. Register the Plugin
Add the plugin entry to your `config.json` (or `drogon_config.json`):

```json
{
    "plugins": [
        {
            "name": "drogon::plugins::AuditLogPlugin",
            "config": {
                "db_client": "default"
            }
        }
    ]
}
```

### 3. Usage in Controllers/Services
In your `drogon_auth` project, you might want to log successful logins in `AuthCtrl.cpp`:

```cpp
#include <drogon/plugins/AuditLogPlugin.hpp>

// ... inside a login handler ...
auto *audit = drogon::app().getPlugin<drogon::plugins::AuditLogPlugin>();
if (audit) {
    Json::Value details;
    details["login_method"] = "standard";
    
    audit->log(user.getValueOfId(), "login_success", req->getPeerAddr().toIp(), details);
}
```

## Usage in Code
To log an action, retrieve the plugin instance and call the `log` method:

```cpp
#include <drogon/plugins/AuditLogPlugin.hpp>

// Inside a controller or service
auto *auditPlugin = drogon::app().getPlugin<drogon::plugins::AuditLogPlugin>();
if (auditPlugin) {
    Json::Value details;
    details["reason"] = "User password changed";
    details["admin_id"] = "optional-admin-uuid";
    
    auditPlugin->log(
        user_uuid,           // std::string
        "password_change",   // std::string
        "192.168.1.1",       // std::string
        details              // Json::Value
    );
}
```

## License
Apache-2.0
