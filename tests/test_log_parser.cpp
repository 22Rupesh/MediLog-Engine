#include "MediLogEngine.h"
#include <gtest/gtest.h>

TEST(LogParserTest, ParseValidInfoLine) {
    auto record = MediLogEngine::parseSingleLine("[2026-08-19 10:14:01] [INFO] [MOD_ECG] Started");
    EXPECT_TRUE(record.valid);
    EXPECT_EQ(record.severity, LogSeverity::INFO);
    EXPECT_EQ(record.subsystemTag, "MOD_ECG");
    EXPECT_EQ(record.message, "Started");
}

TEST(LogParserTest, ParseValidFatalLine) {
    auto record = MediLogEngine::parseSingleLine("[2026-08-19 10:14:18] [FATAL] [MOD_POWER] Power loss");
    EXPECT_TRUE(record.valid);
    EXPECT_EQ(record.severity, LogSeverity::FATAL);
    EXPECT_EQ(record.subsystemTag, "MOD_POWER");
    EXPECT_EQ(record.message, "Power loss");
}

TEST(LogParserTest, ParseMissingTimestamp) {
    auto record = MediLogEngine::parseSingleLine(" [INFO] [MOD_ECG] Started");
    EXPECT_FALSE(record.valid);
}

TEST(LogParserTest, ParseMissingSeverity) {
    auto record = MediLogEngine::parseSingleLine("[2026-08-19 10:14:01] [] [MOD_ECG] Started");
    EXPECT_FALSE(record.valid);
}

TEST(LogParserTest, ParseMissingSubsystem) {
    auto record = MediLogEngine::parseSingleLine("[2026-08-19 10:14:01] [INFO] [] Started");
    EXPECT_FALSE(record.valid);
}

TEST(LogParserTest, ParseEmptyMessage) {
    auto record = MediLogEngine::parseSingleLine("[2026-08-19 10:14:01] [INFO] [MOD_ECG] ");
    EXPECT_FALSE(record.valid);
}

TEST(LogParserTest, ParseUnknownSeverity) {
    auto record = MediLogEngine::parseSingleLine("[2026-08-19 10:14:01] [DEBUG] [MOD_ECG] Started");
    EXPECT_FALSE(record.valid);
    EXPECT_EQ(record.severity, LogSeverity::UNKNOWN);
}

TEST(LogParserTest, ParseMalformedNoBrackets) {
    auto record = MediLogEngine::parseSingleLine("System started successfully");
    EXPECT_FALSE(record.valid);
}
