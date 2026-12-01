# 超音波打磚塊 | Ultrasonic Breakout

以單顆 HC-SR04 與 AMB82 MINI 製作非接觸式打磚塊控制器。手掌靠近向右、遠離向左；遊戲內有 40 塊磚、3 條生命、計分及暫停功能。

## 硬體與環境
- AMB82 MINI、HC-SR04、USB 資料線、麵包板與杜邦線。
- Arduino IDE + Realtek AmebaPro2 / AMB82 MINI 開發板套件；使用已能成功燒錄測距程式的版本。
- Windows、Chrome 或 Edge（支援 Web Serial）、Python 3（只用標準庫啟動本機網頁伺服器）。不需要額外 Arduino 函式庫、npm 或 Python 套件。

## 接線
本次以 AMB82 MINI 的 3.3 V 腳為 HC-SR04 供電，兩者共地。

| HC-SR04 腳位 | AMB82 MINI 腳位 |
| --- | --- |
| VCC | 3.3 V（VDD33） |
| GND | GND（共地） |
| TRIG | PIN 2 |
| ECHO | PIN 1 |

![AMB82 MINI 與 HC-SR04 的 3.3 V 接線圖](hardware/wiring.png)

## 執行步驟
1. Arduino IDE 開啟 `firmware/HCSR04_Distance/HCSR04_Distance.ino`，選 AMB82 MINI 與正確 COM 埠，燒錄。
2. 開 Serial Monitor（115200），確認 `Distance: 27.5 cm` 等距離格式（此為格式示例），關閉 Serial Monitor。
3. 在專案根目錄開啟 PowerShell：
   ```powershell
   cd web
   python -m http.server 8000 --bind 127.0.0.1
   ```
4. 用 Chrome / Edge 開啟 http://localhost:8000 。
5. 點「連接 USB 超音波」，選擇 COM 埠，出現距離後點「開始遊戲」。靠近 5 cm 向右，遠離 50 cm 向左。無有效回波會保持上一位置，超過 800 ms 未收到有效距離會暫停；恢復後按繼續。
6. 若無法連線，確認 Serial Monitor 已關閉、USB 線支援資料傳輸、COM 埠正確。停止伺服器按 Ctrl+C。

## 檔案
- `firmware/`：原始測距程式（沿用使用者提供版本）。
- `web/index.html`：最終超音波專用版（左右反轉），HTML/CSS/JS 合一。
- `hardware/wiring.png`：接線示意圖。
- `test/distance_test.csv`：實測記錄空表，請自行填入真實數據。
- `docs/AI_usage.md`：AI 使用與驗證紀錄草稿。
- `docs/video_script.md`：2–3 分鐘影片拍攝流程。

## 參考資料
- Realtek： https://www.amebaiot.com/en/amebapro2-arduino-gpio-ultrasonic/
- SparkFun HC-SR04： https://www.sparkfun.com/ultrasonic-distance-sensor-hc-sr04.html
- MDN Web Serial： https://developer.mozilla.org/en-US/docs/Web/API/Web_Serial_API
