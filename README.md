## ESP 开发环境搭建
#### VSCode
+ 安装包：[VSCodeUserSetup-x64-1.104.0.zip](https://www.yuque.com/attachments/yuque/0/2025/zip/46180767/1758055412330-416e2868-4fa1-49f3-8e4f-73e4288ff6a1.zip)
+ 插件：`ESP-IDF` 
    - ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758055546120-63ae0e11-ce76-4c3b-be4c-97e6307647aa.png)

#### ESP-IDF
+ 安装包：[https://dl.espressif.com/dl/esp-idf/?idf=4.4](https://dl.espressif.com/dl/esp-idf/?idf=4.4)

#### 插件设置
+ 配置 ESP-IDF 路径
    - ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758055920342-01db96e2-298d-4d0c-8b81-b2d4e8d5140d.png)
+ 修改系统变量
    - ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758068159317-b8142700-2bd0-4269-92c1-314660b258de.png)
    - ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758068182387-6e6a118c-951c-4380-9618-347f45c68d40.png)

#### HelloWorld 项目
+ ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758055707516-7a5728d8-f328-4a1d-beb0-e43fa599c3ee.png)
+ ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758056152596-9d89997b-aaef-4026-b259-6424d034b183.png)
+ ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758056210836-00103899-1bb4-4833-8223-d6b9bb9c7c2d.png)
+ ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758056287204-9a95c20a-eab8-439c-a72a-b92274fb9f69.png)
+ ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758056502042-8d6fe0bd-787b-4c09-83a5-8094319b480f.png)
+   ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758056970409-0458adcd-e52c-4b90-b6ee-de9e4da187dd.png)
    - `#include "esp_spi_flash.h"`替换为 `#include "spi_flash_mmap.h"`
    - ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758057045068-5053c76f-5cc0-427a-8d61-0746b5d4585e.png)
+ ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758057790504-d725bd32-dc4a-4bbd-9b95-f5afb591bd11.png)
+ ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758057886963-cb991a59-608d-498c-97a5-45c5c604e32e.png)

## 小智项目
#### 项目配置
+ 系统时钟频率
    - ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758058538698-b93c5eee-1057-4083-bc7d-874979c07ca0.png)
+ PSRAM
    - ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758058733578-1d458130-2439-41b8-a4fb-5d5afa744ca9.png)
    - ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758058863231-ce7f349e-f711-42b2-b999-688f3127bb39.png)
+ mebdTLS
    - ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758059022979-b11a015a-2ce7-45b4-9eee-f52f875f1496.png)
+ 蓝牙
    - ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758075407731-c09bdc74-a5fd-49bd-8fee-dc87949262c3.png)
    - ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758076376114-d3c6670c-c76b-4a42-8077-6aeaa3b609c4.png)
+ FreeRTOS
    - ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758081128264-604469d7-9ade-4289-8911-d14e5c9750d0.png)
+ 唤醒词
    - ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758086538318-c6994db5-6728-417a-8d35-3472afdeabde.png)
+ LVGL
    - ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758090145862-bcfa266f-3b1c-469c-98c7-aa0ae2161f8e.png)
    - ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758090182229-3ee99c47-6633-4787-a13e-ff48d18e11c4.png)
    - ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758090213796-e9b5354e-e6d2-42ec-adb8-98802388576c.png)
+ main
    - ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758092275960-b2a71717-d4f2-44e5-b75e-8b8ee8f8c998.png)
+ event
    - ![](https://cdn.nlark.com/yuque/0/2025/png/46180767/1758092299636-1c153fbf-27a8-4e02-be2e-f05e02575143.png)

#### 添加组件
```c
idf.py add-dependency "espressif/qrcode^0.1.0~2"
idf.py add-dependency "espressif/esp_codec_dev^1.3.5"
idf.py add-dependency "espressif/esp-sr^2.1.4"
idf.py add-dependency "espressif/esp_audio_codec^2.3.0"
idf.py add-dependency "espressif/esp_websocket_client^1.4.0"
idf.py add-dependency "espressif/esp_lvgl_port^2.6.0"
idf.py add-dependency "78/xiaozhi-fonts^1.3.2"
idf.py add-dependency "espressif/led_strip^3.0.1~1"
idf.py add-dependency "espressif/esp_lcd_touch_gt911^1.1.3"
```

