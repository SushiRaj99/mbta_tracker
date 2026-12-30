#include <unity.h>
#include <cstdlib>
#include <curl/curl.h>
#include "MBTAStreamCurl.h"

static MBTAStreamCurl*    gStream  = nullptr;
static Route              gRoute;
static std::vector<Train> gTrains;
static bool               gFetched = false;

static const char* requireFetch() {
  const char* key = getenv("MBTA_API_KEY");
  if (!key) {
    return "MBTA_API_KEY not set";
  }
  if (!gFetched) {
    gFetched = true;
    gStream  = new MBTAStreamCurl(key);
    gRoute   = gStream->connect("Orange");
    gStream->poll(gTrains);
  }
  return nullptr;
}

void test_route_has_stops() {
  const char* skip = requireFetch();
  if (skip) { TEST_IGNORE_MESSAGE(skip); return; }
  TEST_ASSERT_GREATER_THAN(0, (int)gRoute.stopIds.size());
  TEST_ASSERT_EQUAL(gRoute.stopIds.size(), gRoute.stopNames.size());
}

void test_route_has_direction_names() {
  const char* skip = requireFetch();
  if (skip) { TEST_IGNORE_MESSAGE(skip); return; }
  TEST_ASSERT_FALSE(gRoute.direction0.empty());
  TEST_ASSERT_FALSE(gRoute.direction1.empty());
}

void test_trains_populated() {
  const char* skip = requireFetch();
  if (skip) { TEST_IGNORE_MESSAGE(skip); return; }
  TEST_ASSERT_GREATER_THAN_MESSAGE(0, (int)gTrains.size(), "no trains returned");
}

void test_trains_have_required_fields() {
  const char* skip = requireFetch();
  if (skip) { TEST_IGNORE_MESSAGE(skip); return; }
  for (auto& t : gTrains) {
    TEST_ASSERT_FALSE_MESSAGE(t.label.empty(), "train label is empty");
    TEST_ASSERT_FALSE_MESSAGE(t.status.empty(), "train status is empty");
    TEST_ASSERT_TRUE_MESSAGE(t.directionId == 0 || t.directionId == 1, "invalid direction");
  }
}

int main() {
  curl_global_init(CURL_GLOBAL_DEFAULT);
  UNITY_BEGIN();
  RUN_TEST(test_route_has_stops);
  RUN_TEST(test_route_has_direction_names);
  RUN_TEST(test_trains_populated);
  RUN_TEST(test_trains_have_required_fields);
  int result = UNITY_END();
  delete gStream;
  curl_global_cleanup();
  return result;
}
