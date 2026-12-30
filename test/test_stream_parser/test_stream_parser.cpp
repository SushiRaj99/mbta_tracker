#include <unity.h>
#include <ArduinoJson.h>
#include "StreamParser.h"

static bool feedString(StreamParser& parser, const std::string& s, StreamEvent& out) {
  for (char c : s)
    if (parser.feed(c, out)) return true;
  return false;
}

static std::string chunkedWrap(const std::string& body, size_t chunkSize) {
  std::string result;
  for (size_t i = 0; i < body.size(); i += chunkSize) {
    std::string chunk = body.substr(i, chunkSize);
    char buf[16];
    snprintf(buf, sizeof(buf), "%zx", chunk.size());
    result += std::string(buf) + "\r\n" + chunk + "\r\n";
  }
  result += "0\r\n\r\n";
  return result;
}

void test_plain_reset_event() {
  StreamParser parser;
  StreamEvent event;
  std::string raw = "event: reset\r\ndata: {\"hello\":\"world\"}\r\n\r\n";
  TEST_ASSERT_TRUE(feedString(parser, raw, event));
  TEST_ASSERT_EQUAL_STRING("reset", event.type.c_str());
  JsonDocument doc;
  deserializeJson(doc, event.data);
  TEST_ASSERT_EQUAL_STRING("world", doc["hello"] | "");
}

void test_plain_update_event() {
  StreamParser parser;
  StreamEvent event;
  std::string raw = "event: update\r\ndata: {\"id\":\"y1234\"}\r\n\r\n";
  TEST_ASSERT_TRUE(feedString(parser, raw, event));
  TEST_ASSERT_EQUAL_STRING("update", event.type.c_str());
  JsonDocument doc;
  deserializeJson(doc, event.data);
  TEST_ASSERT_EQUAL_STRING("y1234", doc["id"] | "");
}

void test_multiple_events_in_sequence() {
  StreamParser parser;
  StreamEvent event;
  std::string raw =
    "event: reset\r\ndata: {\"n\":1}\r\n\r\n"
    "event: update\r\ndata: {\"n\":2}\r\n\r\n";
  int count = 0;
  for (char c : raw)
    if (parser.feed(c, event)) count++;
  TEST_ASSERT_EQUAL(2, count);
}

void test_chunked_single_chunk() {
  StreamParser parser;
  parser.setChunked(true);
  StreamEvent event;
  std::string body = "event: reset\r\ndata: {\"id\":\"y1\"}\r\n\r\n";
  TEST_ASSERT_TRUE(feedString(parser, chunkedWrap(body, body.size()), event));
  TEST_ASSERT_EQUAL_STRING("reset", event.type.c_str());
  JsonDocument doc;
  deserializeJson(doc, event.data);
  TEST_ASSERT_EQUAL_STRING("y1", doc["id"] | "");
}

void test_chunked_data_line_spans_chunk_boundary() {
  StreamParser parser;
  parser.setChunked(true);
  StreamEvent event;
  std::string body = "event: reset\r\ndata: {\"id\":\"y1234\",\"status\":\"STOPPED_AT\"}\r\n\r\n";
  TEST_ASSERT_TRUE(feedString(parser, chunkedWrap(body, 10), event));
  TEST_ASSERT_EQUAL_STRING("reset", event.type.c_str());
  JsonDocument doc;
  deserializeJson(doc, event.data);
  TEST_ASSERT_EQUAL_STRING("y1234", doc["id"] | "");
  TEST_ASSERT_EQUAL_STRING("STOPPED_AT", doc["status"] | "");
}

void test_chunked_very_small_chunks() {
  StreamParser parser;
  parser.setChunked(true);
  StreamEvent event;
  std::string body = "event: update\r\ndata: {\"id\":\"y99\"}\r\n\r\n";
  TEST_ASSERT_TRUE(feedString(parser, chunkedWrap(body, 3), event));
  TEST_ASSERT_EQUAL_STRING("update", event.type.c_str());
  JsonDocument doc;
  deserializeJson(doc, event.data);
  TEST_ASSERT_EQUAL_STRING("y99", doc["id"] | "");
}

void test_reset_with_flat_array() {
  StreamParser parser;
  StreamEvent event;
  std::string data =
    "["
    "{\"id\":\"70036\",\"type\":\"stop\","
    "\"attributes\":{\"name\":\"Oak Grove\"},"
    "\"relationships\":{\"parent_station\":{\"data\":null}}},"
    "{\"id\":\"y1498\",\"type\":\"vehicle\","
    "\"attributes\":{\"label\":\"1498\",\"direction_id\":0,\"current_status\":\"STOPPED_AT\"},"
    "\"relationships\":{\"stop\":{\"data\":{\"id\":\"70036\"}}}}"
    "]";
  std::string raw = "event: reset\r\ndata: " + data + "\r\n\r\n";
  TEST_ASSERT_TRUE(feedString(parser, raw, event));
  JsonDocument doc;
  deserializeJson(doc, event.data);
  TEST_ASSERT_TRUE(doc.as<JsonArray>());
  TEST_ASSERT_EQUAL(2, doc.as<JsonArray>().size());
  TEST_ASSERT_EQUAL_STRING("stop",    doc[0]["type"] | "");
  TEST_ASSERT_EQUAL_STRING("vehicle", doc[1]["type"] | "");
  TEST_ASSERT_EQUAL_STRING("1498",    doc[1]["attributes"]["label"] | "");
  TEST_ASSERT_EQUAL_STRING("Oak Grove", doc[0]["attributes"]["name"] | "");
}

void test_reset_chunked_with_flat_array() {
  StreamParser parser;
  parser.setChunked(true);
  StreamEvent event;
  std::string data =
    "["
    "{\"id\":\"y1498\",\"type\":\"vehicle\","
    "\"attributes\":{\"label\":\"1498\",\"direction_id\":0,\"current_status\":\"STOPPED_AT\"},"
    "\"relationships\":{\"stop\":{\"data\":{\"id\":\"70036\"}}}}"
    "]";
  std::string body = "event: reset\r\ndata: " + data + "\r\n\r\n";
  TEST_ASSERT_TRUE(feedString(parser, chunkedWrap(body, 16), event));
  JsonDocument doc;
  deserializeJson(doc, event.data);
  TEST_ASSERT_EQUAL_STRING("y1498", doc[0]["id"] | "");
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_plain_reset_event);
  RUN_TEST(test_plain_update_event);
  RUN_TEST(test_multiple_events_in_sequence);
  RUN_TEST(test_chunked_single_chunk);
  RUN_TEST(test_chunked_data_line_spans_chunk_boundary);
  RUN_TEST(test_chunked_very_small_chunks);
  RUN_TEST(test_reset_with_flat_array);
  RUN_TEST(test_reset_chunked_with_flat_array);
  return UNITY_END();
}
