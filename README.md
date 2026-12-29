# ESP32 telemetry starter

A small PlatformIO / Arduino example for distinguishing a reboot from a Wi-Fi outage. It logs a JSON line over serial every two seconds, even while disconnected. No cloud account or broker required.

## Try it on a spare ESP32 DevKit

With PlatformIO Core installed, run `pio run` to compile. Confirm the board and port before flashing since an upload replaces the installed sketch.

    pio run -t upload
    pio device monitor -b 115200

Without credentials, online is false and rssi_dbm is null. For a Wi-Fi test create a local, ignored file called **src/wifi_local.h** containing two constants.

    constexpr char WIFI_NAME[] = "your-test-network";
    constexpr char WIFI_PASS[] = "your-test-password";

Rebuild and upload. Use a dedicated test network. Credentials are compiled into the firmware, so keep the binary private.

## Run a disconnect test

1. Collect several samples with Wi-Fi connected.
2. Switch off your test access point. Look for the online flag changing while sequence numbers continue.
3. Restore the access point and observe whether the connection recovers.
4. Reset the board. Compare the boot marker and sequence counter with the previous samples.

Example serial output

    {"boot":8753,"seq":4,"uptime_ms":10000,"heap_bytes":223104,"online":true,"rssi_dbm":-62}

The random boot marker is diagnostic only. Uptime wraps after about 49 days. A connected station does not prove internet or broker connectivity.

[Explore embedded engineering services](https://umerarshad.dev/?utm_source=github&utm_medium=readme&utm_campaign=esp32#contact)
