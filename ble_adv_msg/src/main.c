#include <zephyr/kernel.h>
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/hci.h>

#define DEVICE_NAME "VISICS_BLE"

static uint8_t mfg_data[] = {
    0xFF, 0xFF,   // Company ID
    'T', 'A', 'G', '0', '1'
};


static const struct bt_data ad[] = {

    BT_DATA(BT_DATA_FLAGS,
            (BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR),
            1),
    BT_DATA(BT_DATA_NAME_COMPLETE,
            DEVICE_NAME,
            sizeof(DEVICE_NAME) - 1),
    BT_DATA(BT_DATA_MANUFACTURER_DATA,
            mfg_data,
            sizeof(mfg_data)),
};
static const struct bt_data sd[] = {

    BT_DATA(BT_DATA_NAME_COMPLETE,
            DEVICE_NAME,
            sizeof(DEVICE_NAME) - 1),
};

int main(void)
{
    int err;

    printk("Starting BLE Advertiser...\n");

    err = bt_enable(NULL);

    if (err) {
        printk("Bluetooth init failed (err %d)\n", err);
        return 0;
    }

    printk("Bluetooth initialized\n");

    struct bt_le_adv_param adv_param = {
        .interval_min = 80,
        .interval_max = 160,
    };

   err = bt_le_adv_start(&adv_param,
                      ad,
                      ARRAY_SIZE(ad),
                      sd,
                      ARRAY_SIZE(sd));
    if (err) {
        printk("Advertising failed (err %d)\n", err);
        return 0;
    }

    printk("Advertising started\n");

    while (1) {
        k_sleep(K_SECONDS(1));
    }
}