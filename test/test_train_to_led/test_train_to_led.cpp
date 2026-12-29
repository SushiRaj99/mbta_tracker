#include <unity.h>
#include "TrainToLED.h"

static Route makeRoute() {
  Route r;
  r.line = "Orange";
  r.stopIds = {"stop-0", "stop-1", "stop-2"};
  return r;
}

static Train makeTrain(int dir, const std::string& status, const std::string& stopId) {
  Train t;
  t.directionId = dir;
  t.status = status;
  t.stopId = stopId;
  return t;
}

void test_stopped_at_maps_to_station_index() {
  TrainToLED mapper(makeRoute(), 255, 100, 0);
  auto entries = mapper.stationsFrame({makeTrain(0, "STOPPED_AT", "stop-1")}, 0);
  TEST_ASSERT_EQUAL(1, entries.size());
  TEST_ASSERT_EQUAL(1, entries[0].index);
  TEST_ASSERT_FALSE(entries[0].pulse);
}

void test_incoming_at_maps_to_station_index() {
  TrainToLED mapper(makeRoute(), 255, 100, 0);
  auto entries = mapper.stationsFrame({makeTrain(0, "INCOMING_AT", "stop-1")}, 0);
  TEST_ASSERT_EQUAL(1, entries.size());
  TEST_ASSERT_EQUAL(1, entries[0].index);
  TEST_ASSERT_FALSE(entries[0].pulse);
}

void test_in_transit_not_in_stations_frame() {
  TrainToLED mapper(makeRoute(), 255, 100, 0);
  auto entries = mapper.stationsFrame({makeTrain(0, "IN_TRANSIT_TO", "stop-1")}, 0);
  TEST_ASSERT_EQUAL(0, entries.size());
}

void test_in_transit_dir0_maps_to_spacer() {
  TrainToLED mapper(makeRoute(), 255, 100, 0);
  auto entries = mapper.spacersFrame({makeTrain(0, "IN_TRANSIT_TO", "stop-1")}, 0);
  TEST_ASSERT_EQUAL(1, entries.size());
  TEST_ASSERT_EQUAL(0, entries[0].index);
  TEST_ASSERT_TRUE(entries[0].pulse);
}

void test_in_transit_dir1_maps_to_spacer() {
  TrainToLED mapper(makeRoute(), 255, 100, 0);
  auto entries = mapper.spacersFrame({makeTrain(1, "IN_TRANSIT_TO", "stop-1")}, 1);
  TEST_ASSERT_EQUAL(1, entries.size());
  TEST_ASSERT_EQUAL(1, entries[0].index);
  TEST_ASSERT_TRUE(entries[0].pulse);
}

void test_direction_filters_stations_correctly() {
  TrainToLED mapper(makeRoute(), 255, 100, 0);
  std::vector<Train> trains = {
    makeTrain(0, "STOPPED_AT", "stop-0"),
    makeTrain(1, "STOPPED_AT", "stop-2"),
  };
  auto dir0 = mapper.stationsFrame(trains, 0);
  auto dir1 = mapper.stationsFrame(trains, 1);
  TEST_ASSERT_EQUAL(1, dir0.size());
  TEST_ASSERT_EQUAL(0, dir0[0].index);
  TEST_ASSERT_EQUAL(1, dir1.size());
  TEST_ASSERT_EQUAL(2, dir1[0].index);
}

void test_unknown_stop_is_skipped() {
  TrainToLED mapper(makeRoute(), 255, 100, 0);
  auto entries = mapper.stationsFrame({makeTrain(0, "STOPPED_AT", "stop-99")}, 0);
  TEST_ASSERT_EQUAL(0, entries.size());
}

void test_in_transit_at_terminal_stop_is_skipped() {
  TrainToLED mapper(makeRoute(), 255, 100, 0);
  auto entries = mapper.spacersFrame({makeTrain(0, "IN_TRANSIT_TO", "stop-0")}, 0);
  TEST_ASSERT_EQUAL(0, entries.size());
}

void test_stopped_at_uses_line_color() {
  TrainToLED mapper(makeRoute(), 255, 100, 0);
  auto entries = mapper.stationsFrame({makeTrain(0, "STOPPED_AT", "stop-0")}, 0);
  TEST_ASSERT_EQUAL(1, entries.size());
  TEST_ASSERT_EQUAL(255, entries[0].r);
  TEST_ASSERT_EQUAL(100, entries[0].g);
  TEST_ASSERT_EQUAL(0,   entries[0].b);
}

void test_in_transit_at_terminal_stop_dir1_is_skipped() {
  TrainToLED mapper(makeRoute(), 255, 100, 0);
  auto entries = mapper.spacersFrame({makeTrain(1, "IN_TRANSIT_TO", "stop-2")}, 1);
  TEST_ASSERT_EQUAL(0, entries.size());
}

void test_in_transit_multi_spacer_indices() {
  TrainToLED mapper(makeRoute(), 255, 100, 0, 2);
  auto entries = mapper.spacersFrame({makeTrain(0, "IN_TRANSIT_TO", "stop-1")}, 0);
  TEST_ASSERT_EQUAL(2, entries.size());
  TEST_ASSERT_EQUAL(0, entries[0].index);
  TEST_ASSERT_EQUAL(1, entries[1].index);
}

void test_in_transit_multi_spacer_gradient_dir0() {
  TrainToLED mapper(makeRoute(), 255, 100, 0, 2);
  auto entries = mapper.spacersFrame({makeTrain(0, "IN_TRANSIT_TO", "stop-1")}, 0);
  TEST_ASSERT_EQUAL(2, entries.size());
  TEST_ASSERT_LESS_THAN(entries[1].r, entries[0].r);
}

void test_in_transit_multi_spacer_gradient_dir1() {
  TrainToLED mapper(makeRoute(), 255, 100, 0, 2);
  auto entries = mapper.spacersFrame({makeTrain(1, "IN_TRANSIT_TO", "stop-1")}, 1);
  TEST_ASSERT_EQUAL(2, entries.size());
  TEST_ASSERT_GREATER_THAN(entries[1].r, entries[0].r);
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_stopped_at_maps_to_station_index);
  RUN_TEST(test_incoming_at_maps_to_station_index);
  RUN_TEST(test_in_transit_not_in_stations_frame);
  RUN_TEST(test_in_transit_dir0_maps_to_spacer);
  RUN_TEST(test_in_transit_dir1_maps_to_spacer);
  RUN_TEST(test_direction_filters_stations_correctly);
  RUN_TEST(test_unknown_stop_is_skipped);
  RUN_TEST(test_in_transit_at_terminal_stop_is_skipped);
  RUN_TEST(test_in_transit_at_terminal_stop_dir1_is_skipped);
  RUN_TEST(test_stopped_at_uses_line_color);
  RUN_TEST(test_in_transit_multi_spacer_indices);
  RUN_TEST(test_in_transit_multi_spacer_gradient_dir0);
  RUN_TEST(test_in_transit_multi_spacer_gradient_dir1);
  UNITY_END();
}
