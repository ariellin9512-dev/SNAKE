# Snake 貪食蛇　Arduino 搖桿版

把我用 C 語言和 raylib 寫的貪食蛇，改成可以用自己做的 Arduino 搖桿來玩。吃到食物或撞到時，搖桿上的蜂鳴器會響、LED 會亮。

## 材料

| 材料 | 數量 |
|---|---|
| Arduino Uno + USB 線 | 1 |
| 雙軸搖桿模組 KY-023 | 1 |
| 無源蜂鳴器模組 | 1 |
| LED 紅、綠、藍 | 各 1 |
| 220Ω 電阻 | 3 |
| 小麵包板 | 1 |
| 杜邦線（母對公、公對公） | 若干 |

## 接線

| 零件 | Arduino |
|---|---|
| 搖桿 GND / +5V | GND / 5V |
| 搖桿 VRx / VRy | A0 / A1 |
| 搖桿 SW（往下壓） | D2 |
| 蜂鳴器 S / + / − | D8 / 5V / GND |
| 紅 / 綠 / 藍 LED（各串 220Ω） | D9 / D10 / D11 |

Uno 只有一個 5V，搖桿和蜂鳴器都要用，所以先把 5V 和 GND 接到麵包板的 + − 長條，再從那裡分出去。

## 玩法

| 操作 | 功能 |
|---|---|
| 推搖桿 上下左右 | 移動方向 |
| 往下壓搖桿 | 開始遊戲、輸了重新開始 |

鍵盤照樣可以玩（方向鍵、WASD、Enter）。

| 遊戲事件 | 聲音 | 燈 |
|---|---|---|
| 開始遊戲 | 上升三個音 | 全部熄滅 |
| 吃到普通食物 | 嗶一聲 | 綠燈閃一下 |
| 吃到紅色特殊食物（變快） | 往上的音 | 紅燈亮著，直到速度恢復 |
| 吃到藍色特殊食物（變慢） | 往下的音 | 藍燈亮著，直到速度恢復 |
| 吃到綠色特殊食物 | 三個音 | 綠燈亮一下 |
| Game Over | 往下掉的四個音 | 全部燈一直閃 |

## 怎麼執行

1. 用 Arduino IDE 打開 `arduino/joystick_controller/joystick_controller.ino`，選板子 Arduino Uno，選對的 COM 埠，按上傳。上傳成功時三顆燈會一起亮一下。
2. 記下 Arduino 的 COM 埠（Arduino IDE 的「工具 → 連接埠」會顯示，例如 COM3）。
3. **把 Arduino IDE 關掉**（它的序列埠監控視窗開著的話，遊戲會連不上）。
4. 在這個資料夾編譯並執行：

```bash
make
./snake COM3
```

COM3 換成你自己的埠。開始畫面出現 `Joystick connected` 就是連上了；出現 `No joystick` 表示沒連到，只能用鍵盤。

## 檔案

| 檔案 | 做什麼 |
|---|---|
| src/main.c | 開視窗、連接 Arduino、跑主迴圈 |
| src/game.c / game.h | 遊戲流程、分數、切換畫面；讀搖桿指令、送事件給 Arduino |
| src/snake.c / snake.h | 移動、變長、撞到沒 |
| src/food.c / food.h | 食物位置、特殊食物 |
| src/serial.c / serial.h | 電腦和 Arduino 之間的 USB 序列傳輸 |
| arduino/joystick_controller/joystick_controller.ino | Arduino 程式：讀搖桿、控制蜂鳴器和 LED |

## 運作方式

電腦和 Arduino 透過 USB 互傳一個字元：

- Arduino → 電腦：`U` `D` `L` `R`（方向）、`E`（按下搖桿）
- 電腦 → Arduino：`s` 開始、`f` 普通食物、`r` 紅色、`b` 藍色、`g` 綠色、`o` Game Over

Arduino 讀搖桿時用的是類比值（0～1023），中間約 512，小於 300 或大於 700 才算有推。同一個方向只送一次，避免一直重複送。蜂鳴器的聲音不用 `delay()` 等，而是用 `millis()` 計時一個音一個音放，這樣放音樂的時候搖桿還是可以操作。

## 問題解決

- **方向反了**：每個搖桿模組的方向可能不一樣，把 `.ino` 裡的 `'U'` 和 `'D'`（或 `'L'` 和 `'R'`）對調。
- **蜂鳴器只會一種聲音**：買到的是有源蜂鳴器，要換無源的。
- **LED 不亮**：檢查長腳有沒有接在電阻那一邊。
