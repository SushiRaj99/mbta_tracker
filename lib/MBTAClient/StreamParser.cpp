#include "StreamParser.h"
#include <cstdlib>

void StreamParser::setChunked(bool c) {
  chunked = c;
}

void StreamParser::reset() {
  lineBuffer.clear();
  eventType.clear();
  dataLine.clear();
  chunked = false;
  chunkState = CHUNK_SIZE;
  chunkBytes = 0;
  chunkSizeHex.clear();
}

bool StreamParser::feed(char c, StreamEvent& out) {
  if (chunked) {
    switch (chunkState) {
    case CHUNK_SIZE:
      if (c == '\r') chunkState = CHUNK_SIZE_CR;
      else            chunkSizeHex += c;
      return false;
    case CHUNK_SIZE_CR:
      if (c == '\n') {
        chunkBytes = strtoul(chunkSizeHex.c_str(), nullptr, 16);
        chunkSizeHex.clear();
        chunkState = chunkBytes == 0 ? CHUNK_SIZE : CHUNK_DATA;
      }
      return false;
    case CHUNK_DATA:
      chunkBytes--;
      if (chunkBytes == 0) chunkState = CHUNK_TERM_CR;
      break;
    case CHUNK_TERM_CR:
      if (c == '\r') chunkState = CHUNK_TERM_LF;
      return false;
    case CHUNK_TERM_LF:
      if (c == '\n') chunkState = CHUNK_SIZE;
      return false;
    }
  }

  if (c == '\n') {
    if (!lineBuffer.empty() && lineBuffer.back() == '\r')
      lineBuffer.pop_back();
    std::string line = lineBuffer;
    lineBuffer.clear();

    if (line.empty()) {
      if (!eventType.empty() && !dataLine.empty()) {
        out.type = eventType;
        out.data = dataLine;
        eventType.clear();
        dataLine.clear();
        return true;
      }
      eventType.clear();
      dataLine.clear();
    } else if (line.rfind("event:", 0) == 0) {
      eventType = line.substr(6);
      if (!eventType.empty() && eventType[0] == ' ') eventType = eventType.substr(1);
    } else if (line.rfind("data:", 0) == 0) {
      dataLine = line.substr(5);
      if (!dataLine.empty() && dataLine[0] == ' ') dataLine = dataLine.substr(1);
    }
  } else {
    lineBuffer += c;
  }
  return false;
}
