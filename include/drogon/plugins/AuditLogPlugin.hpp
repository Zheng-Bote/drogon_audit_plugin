/**
 * SPDX-License-Identifier: Apache-2.0
 *
 * @file AuditLogPlugin.hpp
 * @brief Drogon Plugin for Audit Logging
 */

#pragma once

#include <drogon/plugins/Plugin.h>
#include <string>
#include <json/json.h>

namespace drogon {
namespace plugins {

class AuditLogPlugin : public drogon::Plugin<AuditLogPlugin> {
public:
    AuditLogPlugin() {}

    /// This method is called by the framework after the plugin is loaded.
    void initAndStart(const Json::Value &config) override;

    /// This method is called by the framework before the plugin is destroyed.
    void shutdown() override;

    /**
     * @brief Log an action to the audit_log table.
     * 
     * @param userId The ID of the user performing the action (optional).
     * @param action The name of the action.
     * @param ipAddress The IP address of the client.
     * @param details A JSON object containing additional details.
     */
    void log(const std::string &userId, 
             const std::string &action, 
             const std::string &ipAddress, 
             const Json::Value &details);

private:
    std::string db_client_name_{"default"};
};

} // namespace plugins
} // namespace drogon
