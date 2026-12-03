/**
 * wm_strings_wordclock.h
 * German strings and the WordClock look for the WiFiManager setup portal.
 * Based on wm_strings_en.h of WiFiManager (tzapu/WiFiManager, MIT license),
 * selected with -D WM_STRINGS_FILE in platformio.ini. This folder is on the
 * include path of the WiFiManager library (-I in build_flags).
 *
 * @author Creator tzapu
 * @author tablatronix
 * @version 0.0.0
 * @license MIT
 */

#ifndef _WM_STRINGS_WORDCLOCK_H_
#define _WM_STRINGS_WORDCLOCK_H_

#ifndef WIFI_MANAGER_OVERRIDE_STRINGS
// !!! ABOVE WILL NOT WORK if you define in your sketch, must be build flag, if
// anyone one knows how to order includes to be able to do this it would be
// neat.. I have seen it done..

// strings files must include a consts file!
#include "wm_consts_en.h" // include constants, tokens, routes

const char WM_LANGUAGE[] PROGMEM = "de-DE"; // i18n lang code

const char HTTP_HEAD_START[] PROGMEM =
    "<!DOCTYPE html>"
    "<html lang='de'><head>"
    "<meta name='format-detection' content='telephone=no'>"
    "<meta charset='UTF-8'>"
    "<meta name='viewport' content='width=device-width,initial-scale=1'/><meta "
    "name='color-scheme' content='light dark'>"
    "<title>{v}</title>";

const char HTTP_SCRIPT[] PROGMEM =
    "<script>function c(l){"
    "document.getElementById('s').value=l.getAttribute('data-ssid')||l."
    "innerText||l.textContent;"
    "p = l.nextElementSibling.classList.contains('l');"
    "document.getElementById('p').disabled = !p;"
    "if(p)document.getElementById('p').focus();};"
    "function f() {var x = "
    "document.getElementById('p');x.type==='password'?x.type='text':x.type='"
    "password';}"
    "</script>"; // @todo add button states, disable on click , show ack ,
                 // spinner etc

const char HTTP_HEAD_END[] PROGMEM =
    "</head><body class='{c}'><div class='wrap'>"; // {c} = _bodyclass
// example of embedded logo, base64 encoded inline, No styling here
// const char HTTP_ROOT_MAIN[]        PROGMEM = "<img title=' alt='
// src='data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAADAAAAAwCAYAAABXAvmHAAADQElEQVRoQ+2YjW0VQQyE7Q6gAkgFkAogFUAqgFQAVACpAKiAUAFQAaECQgWECggVGH1PPrRvn3dv9/YkFOksoUhhfzwz9ngvKrc89JbnLxuA/63gpsCmwCADWwkNEji8fVNgotDM7osI/x777x5l9F6JyB8R4eeVql4P0y8yNsjM7KGIPBORp558T04A+CwiH1UVUItiUQmZ2XMReSEiAFgjAPBeVS96D+sCYGaUx4cFbLfmhSpnqnrZuqEJgJnd8cQplVLciAgX//Cf0ToIeOB9wpmloLQAwpnVmAXgdf6pwjpJIz+XNoeZQQZlODV9vhc1Tuf6owrAk/8qIhFbJH7eI3eEzsvydQEICqBEkZwiALfF70HyHPpqScPV5HFjeFu476SkRA0AzOfy4hYwstj2ZkDgaphE7m6XqnoS7Q0BOPs/sw0kDROzjdXcCMFCNwzIy0EcRcOvBACfh4k0wgOmBX4xjfmk4DKTS31hgNWIKBCI8gdzogTgjYjQWFMw+o9LzJoZ63GUmjWm2wGDc7EvDDOj/1IVMIyD9SUAL0WEhpriRlXv5je5S+U1i2N88zdPuoVkeB+ls4SyxCoP3kVm9jsjpEsBLoOBNC5U9SwpGdakFkviuFP1keblATkTENTYcxkzgxTKOI3jyDxqLkQT87pMA++H3XvJBYtsNbBN6vuXq5S737WqHkW1VgMQNXJ0RshMqbbT33sJ5kpHWymzcJjNTeJIymJZtSQd9NHQHS1vodoFoTMkfbJzpRnLzB2vi6BZAJxWaCr+62BC+jzAxVJb3dmmiLzLwZhZNPE5e880Suo2AZgB8e8idxherqUPnT3brBDTlPxO3Z66rVwIwySXugdNd+5ejhqp/+NmgIwGX3Py3QBmlEi54KlwmjkOytQ+iJrLJj23S4GkOeecg8G091no737qvRRdzE+HLALQoMTBbJgBsCj5RSWUlUVJiZ4SOljb05eLFWgoJ5oY6yTyJp62D39jDANoKKcSocPJD5dQYzlFAFZJflUArgTPZKZwLXAnHmerfJquUkKZEgyzqOb5TuDt1P3nwxobqwPocZA11m4A1mBx5IxNgRH21ti7KbAGiyNn3HoF/gJ0w05A8xclpwAAAABJRU5ErkJggg=='
// /><h1>{v}</h1><h3>WiFiManager</h3>";
const char HTTP_ROOT_MAIN[] PROGMEM =
    "<h1>{t}</h1><h3>{v}</h3><p class='lead'>Verbinde die Uhr mit deinem WLAN "
    "oder stelle sie ohne WLAN ein.</p>";

const char *const HTTP_PORTAL_MENU[] PROGMEM = {
    "<form action='/wifi'    method='get'><button>WLAN "
    "einrichten</button></form><br/>\n", // MENU_WIFI
    "<form action='/0wifi'   method='get'><button>WLAN einrichten (ohne "
    "Suche)</button></form><br/>\n", // MENU_WIFINOSCAN
    "<form action='/info'    method='get'><button "
    "class='g'>Info</button></form><br/>\n", // MENU_INFO
    "<form action='/param'   method='get'><button "
    "class='g'>Einstellungen</button></form><br/>\n", // MENU_PARAM
    "<form action='/close'   method='get'><button "
    "class='g'>Schließen</button></form><br/>\n", // MENU_CLOSE
    "<form action='/restart' method='get'><button class='g'>Neu "
    "starten</button></form><br/>\n", // MENU_RESTART
    "<form action='/exit'    method='get'><button class='g'>Ohne WLAN "
    "weiter</button></form><br/>\n", // MENU_EXIT
    "<form action='/erase'   method='get'><button class='D'>WLAN-Daten "
    "löschen</button></form><br/>\n", // MENU_ERASE
    "<form action='/update'  method='get'><button "
    "class='g'>Firmware-Update</button></form><br/>\n", // MENU_UPDATE
    "<hr><br/>"                                         // MENU_SEP
};

// Credit at the bottom of every portal page (setCustomBodyFooter). One
// image: dark mode inverts it and turns the orange back with hue-rotate.
const char HTTP_WORDCLOCK_CREDIT[] PROGMEM =
    "<p class='credit'>WordClock by <img alt='noahprojects' width='140' "
    "height='20' src='data:image/png;base64,"
    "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"
    "'></p>";

// const char HTTP_PORTAL_OPTIONS[]   PROGMEM = strcat(HTTP_PORTAL_MENU[0] ,
// HTTP_PORTAL_MENU[3] , HTTP_PORTAL_MENU[7]);
const char HTTP_PORTAL_OPTIONS[] PROGMEM = "";
const char HTTP_ITEM_QI[] PROGMEM =
    "<div role='img' aria-label='{r}%' title='{r}%' class='q q-{q} {i} "
    "{h}'></div>"; // rssi icons
const char HTTP_ITEM_QP[] PROGMEM =
    "<div class='q {h}'>{r}%</div>"; // rssi percentage {h} = hidden showperc
                                     // pref
const char HTTP_ITEM[] PROGMEM =
    "<div><a href='#p' onclick='c(this)' "
    "data-ssid='{V}'>{v}</a>{qi}{qp}</div>"; // {q} = HTTP_ITEM_QI, {r} =
                                             // HTTP_ITEM_QP
// const char HTTP_ITEM[]            PROGMEM = "<div><a href='#p'
// onclick='c(this)'>{v}</a> {R} {r}% {q} {e}</div>"; // test all tokens

const char HTTP_FORM_START[] PROGMEM = "<form method='POST' action='{v}'>";
const char HTTP_FORM_WIFI[] PROGMEM =
    "<label for='s'>WLAN-Name</label><input id='s' name='s' maxlength='32' "
    "autocorrect='off' autocapitalize='none' placeholder='{v}'><br/><label "
    "for='p'>Passwort</label><input id='p' name='p' maxlength='64' "
    "type='password' placeholder='{p}'><input type='checkbox' id='showpass' "
    "onclick='f()'> <label for='showpass'>Passwort anzeigen</label><br/>";
const char HTTP_FORM_WIFI_END[] PROGMEM = "";
const char HTTP_FORM_STATIC_HEAD[] PROGMEM = "<hr><br/>";
const char HTTP_FORM_END[] PROGMEM =
    "<br/><br/><button type='submit'>Speichern und verbinden</button></form>";
const char HTTP_FORM_LABEL[] PROGMEM = "<label for='{i}'>{t}</label>";
const char HTTP_FORM_PARAM_HEAD[] PROGMEM = "<hr><br/>";
const char HTTP_FORM_PARAM[] PROGMEM =
    "<br/><input id='{i}' name='{n}' maxlength='{l}' value='{v}' "
    "{c}>\n"; // do not remove newline!

const char HTTP_SCAN_LINK[] PROGMEM =
    "<br/><form action='/wifi?refresh=1' method='POST'><button class='g' "
    "name='refresh' value='1'>Neu suchen</button></form>";
const char HTTP_SAVED[] PROGMEM =
    "<div class='msg'><strong>Gespeichert.</strong><br/>Die Uhr verbindet sich "
    "jetzt mit dem WLAN und zeigt danach ihre IP-Adresse an. Klappt es nicht, "
    "erscheint das WLAN <em>WordClock-Setup</em> wieder.</div>";
const char HTTP_PARAMSAVED[] PROGMEM = "<div class='msg S'>Gespeichert</div>";
const char HTTP_END[] PROGMEM = "</div></body></html>";
const char HTTP_ERASEBTN[] PROGMEM =
    "<br/><form action='/erase' method='get'><button class='D'>WLAN-Daten "
    "löschen</button></form>";
const char HTTP_UPDATEBTN[] PROGMEM =
    "<br/><form action='/update' method='get'><button>Update</button></form>";
const char HTTP_BACKBTN[] PROGMEM =
    "<hr><br/><form action='/' method='get'><button "
    "class='g'>Zurück</button></form>";

const char HTTP_STATUS_ON[] PROGMEM =
    "<div class='msg S'><strong>Verbunden</strong> mit {v}<br/><small>IP "
    "{i}</small></div>";
const char HTTP_STATUS_OFF[] PROGMEM =
    "<div class='msg {c}'><strong>Nicht verbunden</strong> mit "
    "{v}{r}</div>"; // {c=class} {v=ssid} {r=status_off}
const char HTTP_STATUS_OFFPW[] PROGMEM =
    "<br/>Falsches Passwort"; // STATION_WRONG_PASSWORD,  no eps32
const char HTTP_STATUS_OFFNOAP[] PROGMEM =
    "<br/>WLAN nicht gefunden"; // WL_NO_SSID_AVAIL
const char HTTP_STATUS_OFFFAIL[] PROGMEM =
    "<br/>Verbindung fehlgeschlagen"; // WL_CONNECT_FAILED
const char HTTP_STATUS_NONE[] PROGMEM =
    "<div class='msg'>Noch kein WLAN eingerichtet</div>";
const char HTTP_BR[] PROGMEM = "<br/>";

const char HTTP_STYLE[] PROGMEM =
    "<style>"
    ":root{--bg:#f5f4f0;--ink:#1b1b19;--soft:#6f6e69;--line:#dedcd5;--ok:#"
    "2f8a4c;--danger:#c23b30;--mono:ui-monospace,'SF "
    "Mono',menlo,consolas,monospace;color-scheme:light}"
    "@media "
    "(prefers-color-scheme:dark){:root{--bg:#121212;--ink:#ecebe7;--soft:#"
    "8d8c87;--line:#2a2a28;--ok:#6cc27f;--danger:#ef6a5e;color-scheme:dark}.q["
    "role=img]{filter:invert(1)}.credit img{filter:invert(1) "
    "hue-rotate(180deg)}}"
    "*{box-sizing:border-box}"
    "body{margin:0;background:var(--bg);color:var(--ink);font:15px/1.5 "
    "system-ui,-apple-system,'Segoe "
    "UI',roboto,sans-serif;-webkit-text-size-adjust:100%}"
    ".wrap{max-width:440px;margin:0 auto;padding:28px 20px 40px}"
    "h1{margin:0 0 2px;font:500 14px "
    "var(--mono);letter-spacing:.08em;text-transform:uppercase}"
    "h3{margin:0 0 6px;color:var(--soft);font:400 12px "
    "var(--mono);letter-spacing:.06em}"
    ".lead{margin:18px 0 22px;color:var(--soft)}"
    "a{color:var(--ink);text-decoration:none}a:hover{text-decoration:underline}"
    "hr{margin:18px 0 6px;border:0;border-top:1px solid var(--line)}"
    "label{display:block;margin-top:14px;color:var(--soft);font-size:13px}"
    "input,select{width:100%;margin:2px 0 0;padding:8px "
    "2px;border:0;border-bottom:1px solid "
    "var(--line);border-radius:0;background:transparent;color:var(--ink);font:"
    "14px var(--mono)}"
    "input:focus,select:focus{outline:0;border-bottom-color:var(--ink)}"
    "input[type=checkbox],input[type=radio]{width:auto;margin:14px 6px 0 "
    "0;accent-color:var(--ink)}"
    "input[type=checkbox]+label{display:inline;color:var(--ink)}"
    "input[type=color]{height:40px;padding:2px;border:1px solid var(--line)}"
    "input[type=file]{padding:10px 0;font-family:inherit}"
    "button{width:100%;margin:4px 0;padding:12px 16px;border:1px solid "
    "var(--ink);border-radius:0;background:var(--ink);color:var(--bg);font:"
    "12px "
    "var(--mono);letter-spacing:.06em;text-transform:uppercase;cursor:pointer}"
    "button.g{background:transparent;color:var(--ink)}"
    "button.D{border-color:var(--danger);background:transparent;color:var(--"
    "danger)}"
    "button:active{opacity:.6}"
    ".wifi "
    ".wrap>div:not(.msg){display:flex;align-items:center;margin:0;padding:12px "
    "0;border-bottom:1px solid var(--line)}"
    ".wifi .wrap>div:not(.msg)>a{flex:1}"
    ".wifi .wrap:before{content:'WLAN "
    "einrichten';display:block;margin-bottom:14px;font:500 14px "
    "var(--mono);letter-spacing:.08em;text-transform:uppercase}"
    ".msg{margin:22px 0;padding:12px 14px;border:1px solid "
    "var(--line);border-left:3px solid "
    "var(--soft)}.msg.S{border-left-color:var(--ok)}.msg.D{border-left-color:"
    "var(--danger)}.msg.P{border-left-color:var(--ink)}.msg h4{margin:0 0 4px}"
    "dt{margin-top:10px;color:var(--soft);font-size:13px}dd{margin:0;font:13px "
    "var(--mono)}"
    ".credit{display:flex;align-items:center;gap:10px;margin:40px 0 "
    "0;color:var(--soft);font:11px "
    "var(--mono);letter-spacing:.06em;text-transform:uppercase}.credit "
    "img{display:block}"
    ".h{display:none}"
    ":disabled{opacity:.5}"
    ".q{height:16px;margin:0;padding:0 0 0 "
    "8px;text-align:right;min-width:38px}.q.q-0:after{background-position-x:0}."
    "q.q-1:after{background-position-x:-16px}.q.q-2:after{background-position-"
    "x:-32px}.q.q-3:after{background-position-x:-48px}.q.q-4:after{background-"
    "position-x:-64px}.q.l:before{background-position-x:-80px;padding-right:"
    "5px}.q:after,.q:before{content:'';width:16px;height:16px;display:inline-"
    "block;background-repeat:no-repeat;background-position:16px 0;"
    "background-image:url('data:image/"
    "png;base64,iVBORw0KGgoAAAANSUhEUgAAAGAAAAAQCAMAAADeZIrLAAAAJFBMVEX///"
    "8AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAADHJj5lAAAAC3RSTlMAIjN3iJmqu8zd"
    "7vF8pzcAAABsSURBVHja7Y1BCsAwCASNSVo3/v+/"
    "BUEiXnIoXkoX5jAQMxTHzK9cVSnvDxwD8bFx8PhZ9q8FmghXBhqA1faxk92PsxvRc2CCCFdhQC"
    "bRkLoAQ3q/wWUBqG35ZxtVzW4Ed6LngPyBU2CobdIDQ5oPWI5nCUwAAAAASUVORK5CYII=');}"
    // icons @2x media query (32px rescaled)
    "@media (-webkit-min-device-pixel-ratio: 2),(min-resolution: "
    "192dpi){.q:before,.q:after {"
    "background-image:url('data:image/"
    "png;base64,iVBORw0KGgoAAAANSUhEUgAAALwAAAAgCAMAAACfM+KhAAAALVBMVEX///"
    "8AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAADAOrOgAAAADnRSTlMA"
    "ESIzRGZ3iJmqu8zd7gKjCLQAAACmSURBVHgB7dDBCoMwEEXRmKlVY3L//"
    "3NLhyzqIqSUggy8uxnhCR5Mo8xLt+14aZ7wwgsvvPA/ofv9+44334UXXngvb6XsFhO/"
    "VoC2RsSv9J7x8BnYLW+AjT56ud/uePMdb7IP8Bsc/"
    "e7h8Cfk912ghsNXWPpDC4hvN+D1560A1QPORyh84VKLjjdvfPFm++i9EWq0348XXnjhhT+"
    "4dIbCW+WjZim9AKk4UZMnnCEuAAAAAElFTkSuQmCC');"
    "background-size: 95px 16px;}}"
    "</style>";

#ifndef WM_NOHELP
const char HTTP_HELP[] PROGMEM =
    "<br/><h3>Available pages</h3><hr>"
    "<table class='table'>"
    "<thead><tr><th>Page</th><th>Function</th></tr></thead><tbody>"
    "<tr><td><a href='/'>/</a></td>"
    "<td>Menu page.</td></tr>"
    "<tr><td><a href='/wifi'>/wifi</a></td>"
    "<td>Show WiFi scan results and enter WiFi configuration.(/0wifi "
    "noscan)</td></tr>"
    "<tr><td><a href='/wifisave'>/wifisave</a></td>"
    "<td>Save WiFi configuration information and configure device. Needs "
    "variables supplied.</td></tr>"
    "<tr><td><a href='/param'>/param</a></td>"
    "<td>Parameter page</td></tr>"
    "<tr><td><a href='/info'>/info</a></td>"
    "<td>Information page</td></tr>"
    "<tr><td><a href='/u'>/u</a></td>"
    "<td>OTA Update</td></tr>"
    "<tr><td><a href='/close'>/close</a></td>"
    "<td>Close the captiveportal popup, config portal will remain "
    "active</td></tr>"
    "<tr><td>/exit</td>"
    "<td>Exit Config portal, config portal will close</td></tr>"
    "<tr><td>/restart</td>"
    "<td>Reboot the device</td></tr>"
    "<tr><td>/erase</td>"
    "<td>Erase WiFi configuration and reboot device. Device will not reconnect "
    "to a network until new WiFi configuration data is entered.</td></tr>"
    "</table>"
    "<p/>Github <a "
    "href='https://github.com/tzapu/WiFiManager'>https://github.com/tzapu/"
    "WiFiManager</a>.";
#else
const char HTTP_HELP[] PROGMEM = "";
#endif

const char HTTP_UPDATE[] PROGMEM =
    "Neue Firmware hochladen<br/><form method='POST' action='u' "
    "enctype='multipart/form-data' "
    "onchange=\"(function(el){document.getElementById('uploadbin').style."
    "display = el.value=='' ? 'none' : 'initial';})(this)\"><input type='file' "
    "name='update' accept='.bin,application/octet-stream'><button "
    "id='uploadbin' type='submit' class='h "
    "D'>Hochladen</button></form><small><a href='http://192.168.4.1/update' "
    "target='_blank'>Funktioniert im Anmeldefenster evtl. nicht, dann im "
    "Browser http://192.168.4.1 öffnen</a></small>";
const char HTTP_UPDATE_FAIL[] PROGMEM =
    "<div class='msg D'><strong>Update failed!</strong><Br/>Reboot device and "
    "try again</div>";
const char HTTP_UPDATE_SUCCESS[] PROGMEM =
    "<div class='msg S'><strong>Update successful.  </strong> <br/> Device "
    "rebooting now...</div>";

#ifdef WM_JSTEST
const char HTTP_JS[] PROGMEM =
    "<script>function postAjax(url, data, success) {"
    "    var params = typeof data == 'string' ? data : Object.keys(data).map("
    "            function(k){ return encodeURIComponent(k) + '=' + "
    "encodeURIComponent(data[k]) }"
    "        ).join('&');"
    "    var xhr = window.XMLHttpRequest ? new XMLHttpRequest() : new "
    "ActiveXObject(\"Microsoft.XMLHTTP\");"
    "    xhr.open('POST', url);"
    "    xhr.onreadystatechange = function() {"
    "        if (xhr.readyState>3 && xhr.status==200) { "
    "success(xhr.responseText); }"
    "    };"
    "    xhr.setRequestHeader('X-Requested-With', 'XMLHttpRequest');"
    "    xhr.setRequestHeader('Content-Type', "
    "'application/x-www-form-urlencoded');"
    "    xhr.send(params);"
    "    return xhr;}"
    "postAjax('/status', 'p1=1&p2=Hello+World', function(data){ "
    "console.log(data); });"
    "postAjax('/status', { p1: 1, p2: 'Hello World' }, function(data){ "
    "console.log(data); });"
    "</script>";
#endif

// Info html
// @todo remove html elements from progmem, repetetive strings
#ifdef ESP32
const char HTTP_INFO_esphead[] PROGMEM = "<h3>esp32</h3><hr><dl>";
const char HTTP_INFO_chiprev[] PROGMEM = "<dt>Chip rev</dt><dd>{1}</dd>";
const char HTTP_INFO_lastreset[] PROGMEM =
    "<dt>Last reset reason</dt><dd>CPU0: {1}<br/>CPU1: {2}</dd>";
const char HTTP_INFO_aphost[] PROGMEM =
    "<dt>Access point hostname</dt><dd>{1}</dd>";
const char HTTP_INFO_psrsize[] PROGMEM =
    "<dt>PSRAM Size</dt><dd>{1} bytes</dd>";
const char HTTP_INFO_temp[] PROGMEM =
    "<dt>Temperature</dt><dd>{1} C&deg; / {2} F&deg;</dd>";
const char HTTP_INFO_hall[] PROGMEM = "<dt>Hall</dt><dd>{1}</dd>";
#else
const char HTTP_INFO_esphead[] PROGMEM = "<h3>esp8266</h3><hr><dl>";
const char HTTP_INFO_fchipid[] PROGMEM = "<dt>Flash chip ID</dt><dd>{1}</dd>";
const char HTTP_INFO_corever[] PROGMEM = "<dt>Core version</dt><dd>{1}</dd>";
const char HTTP_INFO_bootver[] PROGMEM = "<dt>Boot version</dt><dd>{1}</dd>";
const char HTTP_INFO_lastreset[] PROGMEM =
    "<dt>Last reset reason</dt><dd>{1}</dd>";
const char HTTP_INFO_flashsize[] PROGMEM =
    "<dt>Real flash size</dt><dd>{1} bytes</dd>";
#endif

const char HTTP_INFO_memsmeter[] PROGMEM =
    "<br/><progress value='{1}' max='{2}'></progress></dd>";
const char HTTP_INFO_memsketch[] PROGMEM =
    "<dt>Memory - Sketch size</dt><dd>Used / Total bytes<br/>{1} / {2}";
const char HTTP_INFO_freeheap[] PROGMEM =
    "<dt>Memory - Free heap</dt><dd>{1} bytes available</dd>";
const char HTTP_INFO_wifihead[] PROGMEM = "<br/><h3>WiFi</h3><hr>";
const char HTTP_INFO_uptime[] PROGMEM =
    "<dt>Uptime</dt><dd>{1} mins {2} secs</dd>";
const char HTTP_INFO_chipid[] PROGMEM = "<dt>Chip ID</dt><dd>{1}</dd>";
const char HTTP_INFO_idesize[] PROGMEM =
    "<dt>Flash size</dt><dd>{1} bytes</dd>";
const char HTTP_INFO_sdkver[] PROGMEM = "<dt>SDK version</dt><dd>{1}</dd>";
const char HTTP_INFO_cpufreq[] PROGMEM =
    "<dt>CPU frequency</dt><dd>{1}MHz</dd>";
const char HTTP_INFO_apip[] PROGMEM = "<dt>Access point IP</dt><dd>{1}</dd>";
const char HTTP_INFO_apmac[] PROGMEM = "<dt>Access point MAC</dt><dd>{1}</dd>";
const char HTTP_INFO_apssid[] PROGMEM =
    "<dt>Access point SSID</dt><dd>{1}</dd>";
const char HTTP_INFO_apbssid[] PROGMEM = "<dt>BSSID</dt><dd>{1}</dd>";
const char HTTP_INFO_stassid[] PROGMEM = "<dt>Station SSID</dt><dd>{1}</dd>";
const char HTTP_INFO_staip[] PROGMEM = "<dt>Station IP</dt><dd>{1}</dd>";
const char HTTP_INFO_stagw[] PROGMEM = "<dt>Station gateway</dt><dd>{1}</dd>";
const char HTTP_INFO_stasub[] PROGMEM = "<dt>Station subnet</dt><dd>{1}</dd>";
const char HTTP_INFO_dnss[] PROGMEM = "<dt>DNS Server</dt><dd>{1}</dd>";
const char HTTP_INFO_host[] PROGMEM = "<dt>Hostname</dt><dd>{1}</dd>";
const char HTTP_INFO_stamac[] PROGMEM = "<dt>Station MAC</dt><dd>{1}</dd>";
const char HTTP_INFO_conx[] PROGMEM = "<dt>Connected</dt><dd>{1}</dd>";
const char HTTP_INFO_autoconx[] PROGMEM = "<dt>Autoconnect</dt><dd>{1}</dd>";

const char HTTP_INFO_aboutver[] PROGMEM = "<dt>WiFiManager</dt><dd>{1}</dd>";
const char HTTP_INFO_aboutarduino[] PROGMEM = "<dt>Arduino</dt><dd>{1}</dd>";
const char HTTP_INFO_aboutsdk[] PROGMEM = "<dt>ESP-SDK/IDF</dt><dd>{1}</dd>";
const char HTTP_INFO_aboutdate[] PROGMEM = "<dt>Build date</dt><dd>{1}</dd>";

const char S_brand[] PROGMEM = "WordClock";
const char S_debugPrefix[] PROGMEM = "*wm:";
const char S_y[] PROGMEM = "Ja";
const char S_n[] PROGMEM = "Nein";
const char S_enable[] PROGMEM = "An";
const char S_disable[] PROGMEM = "Aus";
const char S_GET[] PROGMEM = "GET";
const char S_POST[] PROGMEM = "POST";
const char S_NA[] PROGMEM = "Unbekannt";
const char S_passph[] PROGMEM = "********";
const char S_titlewifisaved[] PROGMEM = "WLAN gespeichert";
const char S_titlewifisettings[] PROGMEM = "Gespeichert";
const char S_titlewifi[] PROGMEM = "WLAN einrichten";
const char S_titleinfo[] PROGMEM = "Info";
const char S_titleparam[] PROGMEM = "Einstellungen";
const char S_titleparamsaved[] PROGMEM = "Gespeichert";
const char S_titleexit[] PROGMEM = "Ohne WLAN weiter";
const char S_titlereset[] PROGMEM = "Neustart";
const char S_titleerase[] PROGMEM = "Löschen";
const char S_titleclose[] PROGMEM = "Schließen";
const char S_options[] PROGMEM = "options";
const char S_nonetworks[] PROGMEM =
    "Kein WLAN gefunden. Neu suchen, um es noch einmal zu versuchen.";
const char S_staticip[] PROGMEM = "Static IP";
const char S_staticgw[] PROGMEM = "Static gateway";
const char S_staticdns[] PROGMEM = "Static DNS";
const char S_subnet[] PROGMEM = "Subnet";
const char S_exiting[] PROGMEM = "Die Uhr läuft ohne WLAN weiter.";
const char S_resetting[] PROGMEM = "Die Uhr startet in wenigen Sekunden neu.";
const char S_closing[] PROGMEM =
    "Die Seite kann geschlossen werden, das Portal läuft weiter.";
const char S_error[] PROGMEM = "Ein Fehler ist aufgetreten";
const char S_notfound[] PROGMEM = "File not found\n\n";
const char S_uri[] PROGMEM = "URI: ";
const char S_method[] PROGMEM = "\nMethod: ";
const char S_args[] PROGMEM = "\nArguments: ";
const char S_parampre[] PROGMEM = "param_";

// debug strings
const char D_HR[] PROGMEM = "--------------------";

// softap ssid default prefix
#ifdef ESP8266
const char S_ssidpre[] PROGMEM = "ESP";
#elif defined(ESP32)
const char S_ssidpre[] PROGMEM = "ESP32";
#else
const char S_ssidpre[] PROGMEM = "WM";
#endif

// END WIFI_MANAGER_OVERRIDE_STRINGS
#endif

#endif
