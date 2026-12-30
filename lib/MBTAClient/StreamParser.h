#pragma once
#include <string>

struct StreamEvent {
  std::string type;
  std::string data;
};

class StreamParser {
public:
  void setChunked(bool c);
  bool feed(char c, StreamEvent& out);
  void reset();

private:
  std::string lineBuffer;
  std::string eventType;
  std::string dataLine;

  bool chunked = false;
  enum ChunkState { CHUNK_SIZE, CHUNK_SIZE_CR, CHUNK_DATA, CHUNK_TERM_CR, CHUNK_TERM_LF };
  ChunkState chunkState = CHUNK_SIZE;
  size_t chunkBytes = 0;
  std::string chunkSizeHex;
};
