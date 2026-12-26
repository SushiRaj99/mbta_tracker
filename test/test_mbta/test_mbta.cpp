#include <unity.h>
#include "StubMBTAClient.h"
#include "app.h"
#include "config.h"

void test_config_all_returns_all_lines() {
  Config cfg;
  TEST_ASSERT_EQUAL(8, cfg.all().size());
}

void test_fetchActiveRoutes_returns_only_enabled_lines() {
  Config cfg;
  cfg.orangeLine.enabled = false;
  cfg.blueLine.enabled = true;

  StubMBTAClient stub;
  auto routes = fetchActiveRoutes(stub, cfg);

  TEST_ASSERT_EQUAL(1, routes.size());
  TEST_ASSERT_EQUAL_STRING("Blue", routes[0].line.c_str());
}

void test_fetchActiveRoutes_populates_direction_names() {
  Config cfg;
  cfg.orangeLine.enabled = true;

  StubMBTAClient stub;
  auto routes = fetchActiveRoutes(stub, cfg);

  TEST_ASSERT_EQUAL_STRING("Direction0", routes[0].direction0.c_str());
  TEST_ASSERT_EQUAL_STRING("Direction1", routes[0].direction1.c_str());
}

void test_fetchActiveRoutes_empty_when_none_enabled() {
  Config cfg;
  cfg.orangeLine.enabled = false;

  StubMBTAClient stub;
  auto routes = fetchActiveRoutes(stub, cfg);

  TEST_ASSERT_EQUAL(0, routes.size());
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_config_all_returns_all_lines);
  RUN_TEST(test_fetchActiveRoutes_returns_only_enabled_lines);
  RUN_TEST(test_fetchActiveRoutes_populates_direction_names);
  RUN_TEST(test_fetchActiveRoutes_empty_when_none_enabled);
  return UNITY_END();
}
