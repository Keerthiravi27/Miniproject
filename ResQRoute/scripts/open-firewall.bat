@echo off
:: Run ONCE: right-click this file -> "Run as administrator".
:: Lets the ESP32 and your phone reach the server on port 5000.
netsh advfirewall firewall add rule name="ResQRoute 5000" dir=in action=allow protocol=TCP localport=5000 profile=any
echo.
echo Done. If you see "Access is denied", right-click and choose Run as administrator.
pause
