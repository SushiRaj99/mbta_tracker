#include "MBTAStreamInterface.h"

void MBTAStreamInterface::processEvent(const StreamEvent& event, std::vector<Train>& out) {
  if (event.type == "reset") {
    handleReset(event.data);
  } else if (event.type == "add" || event.type == "update") {
    handleUpdate(event.data);
  } else if (event.type == "remove") {
    handleRemove(event.data);
  }

  out.clear();
  for (auto& kv : vehicles) {
    out.push_back(kv.second);
  }
}

Train MBTAStreamInterface::parseVehicle(JsonObject v) {
  Train t;
  t.label       = v["attributes"]["label"] | "";
  t.directionId = v["attributes"]["direction_id"] | 0;
  t.status      = v["attributes"]["current_status"] | "";
  std::string platformId = v["relationships"]["stop"]["data"]["id"] | "";
  t.stopId   = stopParents.count(platformId) ? stopParents[platformId] : platformId;
  t.stopName = stopNames.count(platformId)   ? stopNames[platformId]   : platformId;
  return t;
}

void MBTAStreamInterface::cacheStop(JsonObject item) {
  std::string id = item["id"] | "";
  if (id.empty()) {
    return;
  }
  stopNames[id] = item["attributes"]["name"] | "";
  std::string parentId = item["relationships"]["parent_station"]["data"]["id"] | "";
  if (!parentId.empty()) {
    stopParents[id] = parentId;
  }
}

void MBTAStreamInterface::handleReset(const std::string& data) {
  vehicles.clear();

  JsonDocument filter;
  filter[0]["id"] = true;
  filter[0]["type"] = true;
  filter[0]["attributes"]["label"] = true;
  filter[0]["attributes"]["direction_id"] = true;
  filter[0]["attributes"]["current_status"] = true;
  filter[0]["attributes"]["name"] = true;
  filter[0]["relationships"]["stop"]["data"]["id"] = true;
  filter[0]["relationships"]["parent_station"]["data"]["id"] = true;

  JsonDocument doc;
  if (deserializeJson(doc, data, DeserializationOption::Filter(filter)) != DeserializationError::Ok) return;

  for (JsonObject item : doc.as<JsonArray>()) {
    std::string type = item["type"] | "";
    std::string id   = item["id"]   | "";
    if (id.empty()) {
      continue;
    }
    if (type == "stop") {
      cacheStop(item);
    }
    if (type == "vehicle") {
      vehicles[id] = parseVehicle(item);
    }
  }
}

void MBTAStreamInterface::handleUpdate(const std::string& data) {
  JsonDocument filter;
  filter["id"] = true;
  filter["type"] = true;
  filter["attributes"]["label"] = true;
  filter["attributes"]["direction_id"] = true;
  filter["attributes"]["current_status"] = true;
  filter["attributes"]["name"] = true;
  filter["relationships"]["stop"]["data"]["id"] = true;
  filter["relationships"]["parent_station"]["data"]["id"] = true;

  JsonDocument doc;
  if (deserializeJson(doc, data, DeserializationOption::Filter(filter)) != DeserializationError::Ok) return;

  std::string type = doc["type"] | "";
  std::string id   = doc["id"]   | "";
  if (id.empty()) {
    return;
  }
  if (type == "stop") {
    cacheStop(doc.as<JsonObject>());
  }
  if (type == "vehicle") {
    vehicles[id] = parseVehicle(doc.as<JsonObject>());
  }
}

void MBTAStreamInterface::handleRemove(const std::string& data) {
  JsonDocument doc;
  if (deserializeJson(doc, data) != DeserializationError::Ok) return;
  std::string id = doc["id"] | "";
  vehicles.erase(id);
}
