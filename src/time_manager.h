// NTP + Europe/Budapest idozona. A visszaszamlalas az ESP32 szinkronizalt orajabol fut (spec 15.).
#pragma once
#include <Arduino.h>
#include <time.h>

#include "config.h"

class TimeManager {
 public:
  void begin(const char *posixTz);  // TZ beallitas; az NTP csak STA-kapcsolattal indul
  void setTimezone(const char *posixTz);  // futas kozben (setup-oldal); a kijelzo azonnal az uj helyi idot mutatja
  const char *timezone() const { return _tz; }
  // POSIX TZ-string formai ellenorzese (nem teljes szintaxis): 3-47 karakter, betu/szam/+-,.:/<>
  static bool validPosixTz(const char *s);
  // Helyi datum+ido a naplohoz/status-hoz: "2026-09-17 15:40"; ures, ha nincs ido.
  static String localDateTime(time_t t);
  void loop(bool staConnected);
  bool synced() const;    // van-e ervenyes (NTP-bol jott) ido
  time_t now() const { return time(nullptr); }
  bool ntpError() const;  // STA el, de hosszu ideje nincs szinkron

  // "HH:MM" helyi idoben (Europe/Budapest); ures, ha nincs ido.
  static String localHHMM(time_t t);
  // "3d04:12:33" / "02:17:32" formatum (masodpercre jar); "--" ha nem pozitiv.
  static String formatRemaining(long seconds);
  // A kijelzo reset-szovege, pl. "RST 02:17:32 @09.17 18:40" / "RST 3d04:12:33 09.24 09:00" (helyi idoben, mindig datummal, max. 26 karakter).
  static String resetText(time_t resetAt, bool synced, time_t now);

  // Kotelezo ujra-belepes (refresh token lejarata, RM-3196). Hatralevo EGESZ napok, lefele kerekitve (24 oran belul 0).
  // RELOGIN_UNKNOWN: nincs pontos ido vagy nincs ismert lejarat (0) — ilyenkor nem mondunk szamot.
  // RELOGIN_EXPIRED: a lejarat elmult.
  static const int RELOGIN_UNKNOWN = -1;
  static const int RELOGIN_EXPIRED = -2;
  static int reloginDaysLeft(uint32_t rtExpiresAt, bool synced, time_t now);
  // A kijelzo cimkeje: "RE-LOGIN 17d" / "RE-LOGIN 0d" / "RE-LOGIN NOW" (lejart) / "RE-LOGIN ?" (ismeretlen).
  static String reloginText(uint32_t rtExpiresAt, bool synced, time_t now);
  // Abszolut lejarat a valasz elettartamabol: now + expiresIn; 0, ha a valasz nem adta vagy nincs pontos ido.
  static uint32_t expiryFrom(uint32_t expiresIn, bool synced, time_t now);

  // ISO-8601 UTC idobelyeg -> epoch. Elfogad: "YYYY-MM-DDTHH:MM:SS[.fff](Z|+HH:MM|-HH:MM)".
  // Altalanos segedfuggveny; hogy a Claude-valasz ilyen formatumot hasznal-e, az ⚠ [feltarando].
  static bool parseIso8601(const char *s, time_t &out);

 private:
  char _tz[TZ_POSIX_MAX + 1] = TZ_EUROPE_BUDAPEST;
  bool _started = false;
  uint32_t _startedMs = 0;
};

extern TimeManager timeManager;
