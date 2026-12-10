
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>

#define DEVICE_NAME "ESP32_BLE"

#define SERVICE_UUID \
"12345678-1234-1234-1234-123456789001"

#define CHARACTERISTIC_UUID \
"12345678-1234-1234-1234-123456789002"

BLECharacteristic *characteristic;

class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer* server) {
    Serial.println("CONNECTED");
  }

  void onDisconnect(BLEServer* server) {
    Serial.println("DISCONNECTED");
    BLEDevice::startAdvertising();
    Serial.println("Advertising again...");
  }
};

void setup() {
  Serial.begin(115200);

  BLEDevice::init(DEVICE_NAME);

  BLEServer *server = BLEDevice::createServer();

  server->setCallbacks(new MyServerCallbacks());

  BLEService *service =
    server->createService(SERVICE_UUID);

  characteristic = service->createCharacteristic(
    CHARACTERISTIC_UUID,
    BLECharacteristic::PROPERTY_READ |
    BLECharacteristic::PROPERTY_WRITE
  );

  characteristic->setValue("Poopenfarten");

  service->start();

  BLEAdvertising *advertising =
    BLEDevice::getAdvertising();

  advertising->addServiceUUID(SERVICE_UUID);
  advertising->setScanResponse(true);

  BLEDevice::startAdvertising();

  Serial.println("BLE READY");
  Serial.println("Waiting for connection...");
}

void loop() {
  delay(1000);
  Serial.print(".");
}
