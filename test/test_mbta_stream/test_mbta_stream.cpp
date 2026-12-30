#include <unity.h>
#include "StubMBTAStream.h"

void test_poll_returns_false_when_no_trains() {
  StubMBTAStream stream;
  stream.connect("Orange");

  std::vector<Train> out;
  TEST_ASSERT_FALSE(stream.poll(out));
  TEST_ASSERT_EQUAL(0, out.size());
}

void test_poll_returns_true_and_clears_pending() {
  StubMBTAStream stream;
  stream.connect("Orange");

  Train t;
  t.label = "1234";
  t.directionId = 0;
  t.status = "STOPPED_AT";
  t.stopId = "stop-0";
  stream.setTrains({t});

  std::vector<Train> out;
  TEST_ASSERT_TRUE(stream.poll(out));
  TEST_ASSERT_EQUAL(1, out.size());
  TEST_ASSERT_EQUAL_STRING("1234", out[0].label.c_str());

  TEST_ASSERT_FALSE(stream.poll(out));
}

void test_poll_returns_all_set_trains() {
  StubMBTAStream stream;
  stream.connect("Orange");

  Train t0, t1;
  t0.label = "1111"; t0.directionId = 0; t0.status = "STOPPED_AT";    t0.stopId = "stop-0";
  t1.label = "2222"; t1.directionId = 1; t1.status = "IN_TRANSIT_TO"; t1.stopId = "stop-1";
  stream.setTrains({t0, t1});

  std::vector<Train> out;
  stream.poll(out);
  TEST_ASSERT_EQUAL(2, out.size());
}

void test_is_connected_after_connect() {
  StubMBTAStream stream;
  TEST_ASSERT_FALSE(stream.isConnected());
  stream.connect("Orange");
  TEST_ASSERT_TRUE(stream.isConnected());
}

void test_disconnect_clears_connected_state() {
  StubMBTAStream stream;
  stream.connect("Orange");
  stream.disconnect();
  TEST_ASSERT_FALSE(stream.isConnected());
}

void test_simulate_disconnect_triggers_reconnect_check() {
  StubMBTAStream stream;
  stream.connect("Orange");
  stream.simulateDisconnect();
  TEST_ASSERT_FALSE(stream.isConnected());
  stream.connect("Orange");
  TEST_ASSERT_TRUE(stream.isConnected());
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_poll_returns_false_when_no_trains);
  RUN_TEST(test_poll_returns_true_and_clears_pending);
  RUN_TEST(test_poll_returns_all_set_trains);
  RUN_TEST(test_is_connected_after_connect);
  RUN_TEST(test_disconnect_clears_connected_state);
  RUN_TEST(test_simulate_disconnect_triggers_reconnect_check);
  return UNITY_END();
}
