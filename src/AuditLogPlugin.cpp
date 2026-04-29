/**
 * SPDX-License-Identifier: Apache-2.0
 *
 * @file AuditLogPlugin.cpp
 * @brief Implementation of the AuditLogPlugin
 */

#include <drogon/plugins/AuditLogPlugin.hpp>
#include <drogon/drogon.h>
#include <print>

using namespace drogon;
using namespace drogon::plugins;

void AuditLogPlugin::initAndStart(const Json::Value &config) {
    if (config.isMember("db_client")) {
        db_client_name_ = config["db_client"].asString();
    }
    
    LOG_INFO << "AuditLogPlugin initialized using db_client: " << db_client_name_;
}

void AuditLogPlugin::shutdown() {
    LOG_INFO << "AuditLogPlugin shutting down.";
}

void AuditLogPlugin::log(const std::string &userId, 
                         const std::string &action, 
                         const std::string &ipAddress, 
                         const Json::Value &details) {
    auto dbClient = drogon::app().getDbClient(db_client_name_);
    
    if (!dbClient) {
        LOG_ERROR << "Database client '" << db_client_name_ << "' not found for AuditLogPlugin!";
        return;
    }

    Json::StreamWriterBuilder writer;
    std::string detailsStr = Json::writeString(writer, details);

    // SQL statement for PostgreSQL
    std::string sql = "INSERT INTO audit_logs (user_id, action, ip_address, details) VALUES ($1, $2, $3, $4)";

    // Prepare parameters
    // Handle empty UUID string for user_id (NULL if empty)
    auto userIdParam = userId.empty() ? std::optional<std::string>() : std::make_optional(userId);

    dbClient->execSqlAsync(
        sql,
        [action](const drogon::orm::Result &r) {
            LOG_TRACE << "Audit log for action '" << action << "' saved successfully.";
        },
        [action](const drogon::orm::DrogonDbException &e) {
            LOG_ERROR << "Failed to save audit log for action '" << action << "': " << e.base().what();
        },
        userIdParam,
        action,
        ipAddress,
        detailsStr
    );
}
