**Ariel Stealer**  
[ap.ples.space](https://ap.ples.space)

Educational use only.

Steals Chromium/Firefox/LibreWolf credentials, cookies, history, Discord tokens, optional screenshot, Roblox cookies (refreshed via auth.roblox.com), game configs, keyword files, and wallets (local + browser extensions). Supports Discord/Telegram/custom C2, password ZIP, startup persistence, Defender exclusions, anti-VM, anti-debug, and Discord injection.

### Build
```bash
npm install
npm start
```

Builder options: name, icon (.ico), output format, webhook, thumbnail, bot token, chat id, C2 URL/field/headers/fields, zip password, cmake path, startup method/name, AppData folder, fake error title/message, PowerShell command.

Checkboxes: Discord webhook (+ @everyone), Telegram, custom C2, startup, Defender, screenshot, debug console, require admin, fake error, Anti-VM, Anti-debug, disable AV + block AV sites, run PowerShell every startup, Discord injection, Donut shellcode.

Defaults: name/`SecurityHealthSystray`, startup process `SecurityHealthSystray.exe`, AppData folder `SecurityHealthSystray`.

Startup methods: HKCU Run + Startup folder, scheduled task (highest privileges), HKLM Run. Task/HKLM need admin.

### Output Formats
Written to `output/`.

| Format | Notes |
|--------|-------|
| exe / scr | Native (or Donut loader) |
| dll / cpl | Native DLL (DllMain + exports) |
| ps1 / bat / cmd / vbs / js / py / jar | Droppers / loaders |
| dat | Raw exe or shellcode |

Donut fork: (Zuigetzu/Donut-CustomHost)

### Custom C2
Multipart POST. File field defaults to `file`. Headers and fields support `{password}` / `{filename}`.

### Flags
`--webhook --thumbnail-url --ping-everyone --telegram-token --chat-id --password --install --startup-method --startup-name --appdata-dir --defender --screenshot --debug --fake-error --error-title --error-message --anti-vm --anti-debug --disable-av --ps-command --ps-every --discord-injection --c2-url --c2-field --c2-headers --c2-fields --out`

### Output
Temp folder `%TEMP%\sysdata` (deleted after upload):  
`credentials/`, `games/` (incl. Roblox), `wallets/`, `discord_tokens.txt`, `discord_accounts.txt`, `system_info.txt`, `summary.txt`, `screenshot.png` (optional), `package-<hostname>.zip`.

### Discord Injection
Local core rewrite. Captures login/register/2FA/backup codes/password/email changes + Stripe/Braintree. Blocks QR login & session listing. (Forked from hackirby/discord-injection)

### Cleanup
`cleaner.bat` removes payload, persistence, Defender exclusions, temp files, and injection. Use `-Force` to skip prompt.

### Screenshots
![Screenshot 1](screenshot1.png)  
![Screenshot 2](screenshot2.png)  
![Discord injection](discordinjection.png)
