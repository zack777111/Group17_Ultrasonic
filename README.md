<img width="1560" height="612" alt="wiring" src="https://github.com/user-attachments/assets/46b03acb-6cf0-496d-9b10-778c1529fabc" />
# 超音波打磚塊

## 必要環境與函式庫

- Arduino IDE 與 Realtek AmebaPro2 開發板套件。韌體使用套件提供的 `Serial`、`pulseIn()` 和 GPIO 功能。 [Realtek 套件安裝說明](https://ameba-doc-arduino-sdk.readthedocs-hosted.com/en/latest/ameba_pro2/amb82-mini/Getting_Started/Getting%20Started%20with%20Ameba.html)
- Python 3。使用標準函式庫 `http.server` 啟動本機伺服器。
- Chrome 或 Edge。網頁使用瀏覽器內建的 Web Serial 讀取距離。

## 執行步驟

1. 依本組接線將 HC-SR04 的 VCC 接 AMB82 MINI 的 3.3 V（VDD33），兩者 GND 共地，TRIG 接 PIN 2，ECHO 接 PIN 1。以 USB 資料線連接開發板與電腦。
2. 用 Arduino IDE 開啟 [HCSR04_Distance.ino](firmware/HCSR04_Distance/HCSR04_Distance.ino)，選擇對應的 AMB82 MINI 板型與 COM 埠並燒錄。
3. 將 Arduino 序列監控視窗設為 115200 baud，確認能看到 `Distance: 27.5 cm` 這類讀值後關閉視窗，讓瀏覽器使用同一個 COM 埠。
4. 在專案根目錄開啟 PowerShell，依序執行以下兩行。

   ```powershell
   cd web
   python -m http.server 8000 --bind 127.0.0.1
   ```

5. 用 Chrome 或 Edge 開啟本機遊戲頁面，點「連接 USB 超音波」，選擇相同的 COM 埠。顯示距離後按「開始遊戲」。[本機遊戲頁面](http://localhost:8000)
