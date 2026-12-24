// On-device OAuth: PKCE-login + token-frissites. Vegpontok/CLIENT_ID/PKCE forrasa: Claude Code 2.1.273 (tervdoksi 2.8).
// A refresh-elv mintaja: Netatmo/NetatmoAccess.cs Refresh() (tervdoksi 2.9). A titkot sehol nem logolja.
#pragma once
#include <Arduino.h>

struct OAuthLogin {
  String verifier;   // PKCE code_verifier (43 karakter, base64url)
  String state;      // CSRF-state
  String authorizeUrl;
};

struct OAuthTokens {
  bool ok = false;
  String access;
  String refresh;    // ha a valasz nem ad ujat, a hivo a regit tartja meg (rotacio opcionalis)
  uint32_t expiresIn = 0;   // masodperc
  // A REFRESH token elettartama masodpercben (0 = a valasz nem adta). Ez a kotelezo ujra-belepes hatarideje
  // (a Claude Code ugyanebbol a valaszbol szamolja a claudeAiOauth.refreshTokenExpiresAt-et).
  // VASON MERVE (2026-12-25, CYD): a mezo "refresh_token_expires_in" (egesz, s; belepeskor 2463657 = ~28,5 nap), es
  // FIX ablak: refreshkor nem csuszik elore, a hatralevo ertek az eltelt idovel fogy. Csak az interaktiv belepes allitja.
  uint32_t rtExpiresIn = 0;
  String scope;
  String error;      // hibaszoveg (naplohoz/kijelzohoz; titkot nem tartalmaz)
  bool invalidGrant = false;  // a refresh/login token vegleg ervenytelen -> ujra-belepes kell
};

// Kozos PKCE-segedek (a tobbi szolgaltato is hasznalja, provider_auth.cpp).
String randomBase64url(size_t nbytes);          // esp_fill_random -> base64url
String pkceChallenge(const String &verifier);  // base64url(SHA-256(verifier))
String urlEncode(const String &s);

// PKCE-login inditasa: verifier+state+challenge generalas, authorize URL osszeallitasa.
// A challenge = base64url(SHA-256(verifier)). Vason ellenorizve az RFC 7636 B. vektorral (tervdoksi 2.9).
bool oauthBeginLogin(OAuthLogin &out);

// A callback-oldalrol beirt "code#state" feldolgozasa: state-egyezes ellenorzese, majd kodcsere tokenre.
// A raw a teljes beirt szoveg (tartalmazhat '#'-et). expectedState a login-bol.
OAuthTokens oauthExchangeCode(const String &raw, const String &verifier, const String &expectedState);

// Refresh token -> uj access (es esetleg rotalt refresh) token.
OAuthTokens oauthRefresh(const char *refreshToken, const char *scope);
