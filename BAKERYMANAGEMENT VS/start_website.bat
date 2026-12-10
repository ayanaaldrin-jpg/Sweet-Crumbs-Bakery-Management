@echo off
cd /d "C:\Users\Ayana Rose\Desktop\BAKERY MANAGEMENT\BAKERYMANAGEMENT VS\Frontend"

echo Starting Sweet Crumbs Bakery...

start "" /B "C:\php\php.exe" -S 127.0.0.1:8081 -t "C:\Users\Ayana Rose\Desktop\BAKERY MANAGEMENT\BAKERYMANAGEMENT VS\Frontend"

timeout /t 3 /nobreak >nul

start "" "http://127.0.0.1:8081/login.html"

exit