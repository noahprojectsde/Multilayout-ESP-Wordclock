#!/usr/bin/env node
/*
 * Renders screenshots of the built web interface with Playwright.
 *
 * The page is loaded from the grunt build output and talks to a mocked
 * WebSocket that answers like a clock with the default configuration
 * (11 x 11 front, no minute LEDs, black background, hostname "wordclock"). The clock time is
 * frozen, so the live preview always shows the same words.
 *
 * Usage:
 *   rm -rf /tmp/wp && PIO_WEBPAGE_TEMP=/tmp/wp PIO_WEBPAGE_TARGET=/tmp/wp.inc \
 *     PIO_ENV_NAME=ESP8266 npx grunt build
 *   node tools/capture_web_screenshots.mjs /tmp/wp
 *
 * Output:
 *   pics/wordclock-webpage-{light,dark}.png  (README, desktop + phone)
 *   docs/Logos/WebFrontend*.png              (manual)
 */
import { mkdir, writeFile } from "node:fs/promises";
import { resolve } from "node:path";
import { createRequire } from "node:module";

const require = createRequire(import.meta.url);
const { chromium } = require("playwright");

const BUILD_DIR = resolve(process.argv[2] ?? "/tmp/wp");
const ROOT = new URL("../", import.meta.url);
const PICS = new URL("pics/", ROOT);
const DOCS = new URL("docs/Logos/", ROOT);

const FIXED_TIME = [2026, 11, 3, 20, 25, 0];

const STATE = {
	command: "set",
	hsb00: 30, hsb01: 80, hsb02: 90,
	hsb10: 0, hsb11: 0, hsb12: 0,
	hsb20: 350, hsb21: 70, hsb22: 90,
	effectBri: 50, effectSpeed: 5, prog: 1, colortype: 1,
	hasSecondsFrame: false, bitmapSymbol: 7,
};

const CONFIG = {
	command: "config",
	ssid: "Heimnetz", timeserver: "europe.pool.ntp.org",
	timezone: "CET-1CEST,M3.5.0,M10.5.0/3", hostname: "wordclock",
	scrollingText: "HELLO",
	h6: 60, h8: 100, h12: 100, h16: 100, h18: 80, h20: 60, h22: 40, h24: 20,
	langVar0: 0, langVar1: 1, langVar2: 1, langVar3: 0, langVar4: 0,
	layVar0: 0, layVar1: 0, layVar2: 1, layVar3: 0, layVar4: 0, layVar5: 1,
	itIsVariant: 0, fireCooling: 65, fireSparking: 120,
	secondVariant: 0, minuteVariant: 0, supportedMinuteVariants: 9,
	clockTypeDef: 22, hasDreiviertel: true, hasTwenty: true,
	isRomanLanguage: false, supportsSecondsFrame: false, hasWeatherLayout: false,
	buildtype: 0, wType: 0, colortype: 1, effectBri: 50, effectSpeed: 5,
	ledPin: 2, powerButtonPin: 255, modeButtonPin: 255, speedButtonPin: 255,
	bootLedBlink: false, bootLedSweep: false, bootShowWifi: true, bootShowIP: true,
	apMode: 1, apSsid: "Wordclock", apActive: true, apClients: 1, apIp: "4.3.2.1",
};

function mockClock({ time, state, config }) {
	const RealDate = Date;
	const fixed = new RealDate(...time).getTime();
	window.Date = class extends RealDate {
		constructor(...args) {
			super(...(args.length ? args : [fixed]));
		}
		static now() {
			return fixed;
		}
	};
	window.WebSocket = class {
		static OPEN = 1;
		constructor() {
			this.readyState = 1;
			setTimeout(() => this.onopen?.({}), 10);
		}
		send(data) {
			const reply = msg => setTimeout(() => this.onmessage?.({ data: JSON.stringify(msg) }), 5);
			const cmd = Number(String(data).slice(0, 3));
			if (cmd === 201) reply(state);
			if (cmd === 200) reply(config);
		}
		close() {}
	};
}

async function openPage(browser, { width, height, theme, mobile = false }) {
	const page = await browser.newPage({
		viewport: { width, height },
		deviceScaleFactor: 2,
		isMobile: mobile,
		hasTouch: mobile,
		colorScheme: theme,
	});
	page.on("pageerror", error => console.error("page error:", error.message));
	await page.addInitScript(mockClock, { time: FIXED_TIME, state: STATE, config: CONFIG });
	await page.goto(`file://${BUILD_DIR}/index.html?lng=de`);
	await page.waitForSelector("#preview-grid span.on");
	await page.waitForTimeout(300);
	return page;
}

async function showTab(page, tab) {
	await page.click(`.tabs a[data-navigation="${tab}"]`);
	await page.waitForTimeout(250);
}

/* Desktop and phone side by side on a neutral background. */
async function composite(browser, theme, desktop, phone) {
	const bg = theme === "dark" ? "#000" : "#e2e1dc";
	const edge = theme === "dark" ? "#3c3c3a" : "#c8c7c2";
	const img = buf => `data:image/png;base64,${buf.toString("base64")}`;
	const page = await browser.newPage({ viewport: { width: 1009, height: 640 }, deviceScaleFactor: 2 });
	await page.setContent(`<!doctype html><style>
		body{margin:0;background:${bg};display:flex;gap:20px;padding:20px;width:max-content}
		img{height:600px;border-radius:15px;outline:1px solid ${edge}}
	</style><img src="${img(desktop)}"><img src="${img(phone)}">`);
	await page.waitForFunction(() => [...document.images].every(i => i.complete));
	const out = await page.locator("body").screenshot();
	await page.close();
	return out;
}

async function readmeShots(browser) {
	for (const theme of ["light", "dark"]) {
		const d = await openPage(browser, { width: 1200, height: 780, theme });
		const desktop = await d.screenshot();
		await d.close();
		const p = await openPage(browser, { width: 390, height: 844, theme, mobile: true });
		const phone = await p.screenshot();
		await p.close();
		await writeFile(new URL(`wordclock-webpage-${theme}.png`, PICS), await composite(browser, theme, desktop, phone));
	}
}

async function docShots(browser) {
	const page = await openPage(browser, { width: 900, height: 900, theme: "light" });
	// The sticky header would cover sections scrolled to the top.
	await page.addStyleTag({ content: ".bar { position: static !important; }" });
	const shoot = async (target, file) => {
		await target.evaluate(el => el.scrollIntoView({ block: "center" }));
		const box = await target.boundingBox();
		const pad = 16;
		const clip = { x: box.x - pad, y: box.y - pad, width: box.width + 2 * pad, height: box.height + 2 * pad };
		await writeFile(new URL(file, DOCS), await page.screenshot({ clip }));
	};
	const group = (selector, file) =>
		shoot(page.locator(selector).locator("xpath=ancestor::*[contains(@class,'grp')][1]"), file);

	await group(".bri-select", "WebFrontendBrightness.png");

	await showTab(page, "functions");
	await group("#mode-symbol", "WebFrontendFunctionsModes.png");
	await page.click("label[for=mode-symbol]");
	await page.waitForTimeout(200);
	await shoot(page.locator("#symbol-box"), "WebFrontendSymbolMode.png");

	await showTab(page, "frontoptions");
	await group("#buildtype", "WebFrontendFrontBuildType.png");

	await showTab(page, "settings");
	await group("#led-pin", "WebFrontendHardwarePins.png");
	await group("#timeserver", "WebFrontendTimeServer.png");
	await group("#timezone", "WebFrontendTimezone.png");
	await group("#ssid", "WebFrontendWifi.png");
	await group("#ap-password-button", "WebFrontendAccessPoint.png");
	await page.close();
}

async function main() {
	await mkdir(PICS, { recursive: true });
	await mkdir(DOCS, { recursive: true });
	const browser = await chromium.launch();
	try {
		await readmeShots(browser);
		await docShots(browser);
	} finally {
		await browser.close();
	}
}

main().catch(error => {
	console.error(error);
	process.exit(1);
});
