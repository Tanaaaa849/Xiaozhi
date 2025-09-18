#include "activation.h"

#include "esp_http_client.h"
#include "esp_crt_bundle.h"
#include "esp_mac.h"
#include "esp_random.h"
#include "nvs.h"
#include "nvs_flash.h"
#include "cJSON.h"
#include "esp_app_desc.h"

#define ACTIVATION_URL "https://api.tenclass.net/xiaozhi/ota/"
#define RESPONSE_FLAG (1 << 0) // http响应处理完成的标志位

static const char *TAG = "activation";
static esp_http_client_handle_t client;
static EventGroupHandle_t event_group;

activation_data_t activation_data;

static void parse_http_response(char *output_buffer, int output_len);

esp_err_t http_event_handler(esp_http_client_event_t *evt)
{
    static char *output_buffer; // Buffer to store response of http request from event handler
    static int output_len;      // Stores number of bytes read
    switch (evt->event_id)
    {
    case HTTP_EVENT_ERROR:
        ESP_LOGD(TAG, "HTTP_EVENT_ERROR");
        break;
    case HTTP_EVENT_ON_CONNECTED:
        ESP_LOGD(TAG, "HTTP_EVENT_ON_CONNECTED");
        break;
    case HTTP_EVENT_HEADER_SENT:
        ESP_LOGD(TAG, "HTTP_EVENT_HEADER_SENT");
        break;
    case HTTP_EVENT_ON_HEADER: // 收到响应头
        ESP_LOGI(TAG, "HTTP_EVENT_ON_HEADER, key=%s, value=%s", evt->header_key, evt->header_value);
        if (strcmp(evt->header_key, "Content-Length") == 0)
        {
            output_len = 0;                    // 表示已经收到数据的长度
            int len = atoi(evt->header_value); // 把数字字符串转成整数  "123" =>123
            output_buffer = malloc(len + 1);
            output_buffer[len] = '\0';
        }

        break;
    case HTTP_EVENT_ON_DATA: // 收到服务器的回应
        // ESP_LOGI(TAG, "HTTP_EVENT_ON_DATA, len=%d", evt->data_len);
        // MY_LOGE("%.*s", evt->data_len, (char *)evt->data);
        // 把每次收到的数据拷贝到output_buffer中
        memcpy(output_buffer + output_len, evt->data, evt->data_len);
        output_len += evt->data_len; // 存储已经copy的长度
        break;
    case HTTP_EVENT_ON_FINISH:
        ESP_LOGI(TAG, "HTTP_EVENT_ON_FINISH");
        // 数据接收完毕
        parse_http_response(output_buffer, output_len);
        break;
    case HTTP_EVENT_DISCONNECTED:
        ESP_LOGI(TAG, "HTTP_EVENT_DISCONNECTED");

        break;
    case HTTP_EVENT_REDIRECT:
        ESP_LOGD(TAG, "HTTP_EVENT_REDIRECT");

        break;
    }
    return ESP_OK;
}

static void parse_http_response(char *output_buffer, int output_len)
{
    MY_LOGE("响应内容: %s", output_buffer);

    cJSON *root = cJSON_ParseWithLength(output_buffer, output_len);
    if (root == NULL)
    {
        MY_LOGE("parse json failed");
        free(output_buffer);
        return;
    }
    cJSON *ws = cJSON_GetObjectItem(root, "websocket");
    if (ws == NULL)
    {
        MY_LOGE("websocket is null");
        cJSON_Delete(root);
        free(output_buffer);
        return;
    }
    
    cJSON *ws_url = cJSON_GetObjectItem(ws, "url");
    activation_data.ws_url = strdup(ws_url->valuestring);
    cJSON *token = cJSON_GetObjectItem(ws, "token");
    activation_data.token = strdup(token->valuestring);
    cJSON *activation = cJSON_GetObjectItem(root, "activation");
    activation_data.is_activated = false;
    if (activation == NULL)
    {
        activation_data.is_activated = true;
        MY_LOGI("已经激活成功!!!");
        MY_LOGI("wsUrl = %s, token = %s, code = %s", activation_data.ws_url, activation_data.token, activation_data.code);
        cJSON_Delete(root);
        free(output_buffer);
        return;
    }
    cJSON *code = cJSON_GetObjectItem(activation, "code");
    activation_data.code = strdup(code->valuestring);

    MY_LOGI("得到激活码: %s", activation_data.code);

    cJSON_Delete(root);
    free(output_buffer);

    // 给对应事件标志位位进行置位
    xEventGroupSetBits(event_group, RESPONSE_FLAG);
}

static char *activation_get_device_id(void)
{
    uint8_t mac[6]={0};
    char *mac_str = (char *)malloc(18);

    esp_read_mac(mac, ESP_MAC_WIFI_STA);
    sprintf(mac_str, "%02x:%02x:%02x:%02x:%02x:%02x", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    return mac_str;
}

static char *activation_get_client_id(void) // uuid
{
    nvs_handle_t nvs_handle;
    esp_err_t err = nvs_open("activation", NVS_READWRITE, &nvs_handle);

    // 格式化为 UUID 字符串
    char *uuid_str = malloc(37);

    size_t len = 0;
    nvs_get_str(nvs_handle, "uuid", NULL, &len); // 测试字符串长度
    if (len > 0)
    {
        err = nvs_get_str(nvs_handle, "uuid", uuid_str, &len);

        if (err == ESP_OK)
        {
            MY_LOGI("读到uuid");
            return uuid_str;
        }
    }

    MY_LOGI("没有读到uuid");

    uint8_t uuid[16];
    for (int i = 0; i < 16; ++i)
    {
        uuid[i] = esp_random() & 0xFF;
    }

    // 设置版本号：UUID version 4 (随机)
    uuid[6] = (uuid[6] & 0x0F) | 0x40;

    // 设置 variant bits：10xx xxxx
    uuid[8] = (uuid[8] & 0x3F) | 0x80;

    sprintf(uuid_str,
            "%02x%02x%02x%02x-"
            "%02x%02x-"
            "%02x%02x-"
            "%02x%02x-"
            "%02x%02x%02x%02x%02x%02x",
            uuid[0],
            uuid[1],
            uuid[2],
            uuid[3],
            uuid[4],
            uuid[5],
            uuid[6],
            uuid[7],
            uuid[8],
            uuid[9],
            uuid[10],
            uuid[11],
            uuid[12],
            uuid[13],
            uuid[14],
            uuid[15]);
    /* 存储uuid */
    nvs_set_str(nvs_handle, "uuid", uuid_str);
    nvs_commit(nvs_handle);
    nvs_close(nvs_handle);

    return uuid_str;
}

static void activation_add_http_requeset_body(void)
{
    cJSON *root = cJSON_CreateObject();

    cJSON *application = cJSON_CreateObject();
    cJSON_AddStringToObject(application, "version", "1.0.1");
    cJSON_AddStringToObject(application, "elf_sha256", esp_app_get_elf_sha256_str());
    cJSON_AddItemToObject(root, "application", application);

    cJSON *board = cJSON_CreateObject();
    cJSON_AddStringToObject(board, "type", "bread-compact-wifi");
    cJSON_AddStringToObject(board, "name", "bread-compact-wifi-128X64");
    cJSON_AddStringToObject(board, "ssid", "Thw");
    cJSON_AddNumberToObject(board, "rssi", -50);
    cJSON_AddNumberToObject(board, "channel", 1);
    cJSON_AddStringToObject(board, "ip", "192.168.1.10");
    cJSON_AddStringToObject(board, "mac", activation_data.device_id);

    cJSON_AddItemToObject(root, "board", board);

    char *body = cJSON_PrintUnformatted(root);

    MY_LOGI("请求体: %s", body);

    esp_http_client_set_post_field(client, body, strlen(body)); // 设置请全体

    cJSON_Delete(root);
}

static void activation_add_http_requeset_header(void)
{
    esp_http_client_set_header(client, "Content-Type", "application/json");
    esp_http_client_set_header(client, "User-Agent", "bread-compact-wifi-128*64/1.0.1");

    char *device_id = activation_get_device_id();
    esp_http_client_set_header(client, "Device-Id", device_id);
    MY_LOGI("Device-Id: %s", device_id);

    char *client_id = activation_get_client_id();
    esp_http_client_set_header(client, "Client-Id", client_id);
    MY_LOGI("Client-Id: %s", client_id);

    activation_data.device_id = strdup(device_id); // 深copy: 复制内容
    activation_data.client_id = strdup(client_id);

    free(device_id);
    free(client_id);
}

static void activation_task(void *params)
{
    // 一直等待用户激活成功
    while (1)
    {
        esp_http_client_config_t config = {
            .url = ACTIVATION_URL,
            .method = HTTP_METHOD_POST,
            .event_handler = http_event_handler,
            .crt_bundle_attach = esp_crt_bundle_attach,
            .transport_type = HTTP_TRANSPORT_OVER_SSL,
            .buffer_size       = 2048,
        };
        // 初始化客户端
        client = esp_http_client_init(&config);
        // 添加请求头
        activation_add_http_requeset_header();
        // 添加请求体
        activation_add_http_requeset_body();
        // 发送http请求
        esp_http_client_perform(client);

        // 等待http响应解析结束
        xEventGroupWaitBits(event_group, RESPONSE_FLAG, pdTRUE, pdFALSE, portMAX_DELAY);
        if (activation_data.is_activated == false)
        {
            MY_LOGI("等待用户激活设备... %s", activation_data.code);
        }
        else
        {
            MY_LOGI("设备已经激活....");
            break;
        }
        vTaskDelay(10 * 1000);
    }

    vTaskDelete(NULL);
    return;
}

void activation_check(void)
{
    // 用于标志http响应解析是否解析结束
    event_group = xEventGroupCreate();
    // 创建一个任务不断进行http请求
    xTaskCreate(activation_task, "activation_task", 6 * 1024, NULL, 5, NULL);
    return;
}
