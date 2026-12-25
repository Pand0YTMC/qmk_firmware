
RGB_MATRIX_EFFECT(aurora_white_ripple)

#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS

static bool aurora_white_ripple(effect_params_t *params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);

    uint16_t now = timer_read();
    uint8_t count = g_last_hit_tracker.count;

    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();

        uint8_t x = g_led_config.point[i].x;
        uint8_t y = g_led_config.point[i].y;

        // Moving Aurora rainbow background
        uint8_t wave = sin8((now / 9) + y * 5);

        hsv_t hsv = {
            (uint8_t)(now / 35 + x * 2 + wave / 10),
            140,
            rgb_matrix_config.hsv.v
        };

        rgb_t rgb = rgb_matrix_hsv_to_rgb(hsv);

        // White ripple overlay from keypresses
        uint8_t white = 0;

        for (uint8_t j = 0; j < count; j++) {
            int16_t dx = x - g_last_hit_tracker.x[j];
            int16_t dy = y - g_last_hit_tracker.y[j];

            uint8_t dist = sqrt16(dx * dx + dy * dy);

            uint16_t radius = scale16by8(
                g_last_hit_tracker.tick[j],
                qadd8(rgb_matrix_config.speed, 1)
            );

            uint16_t diff = radius > dist
                ? radius - dist
                : dist - radius;

            if (diff < 9) {
                uint8_t intensity = 255 - (diff * 28);

                if (intensity > white) {
                    white = intensity;
                }
            }
        }

        // Blend white into the existing Aurora colors
        rgb.r = qadd8(rgb.r, scale8(255 - rgb.r, white));
        rgb.g = qadd8(rgb.g, scale8(255 - rgb.g, white));
        rgb.b = qadd8(rgb.b, scale8(255 - rgb.b, white));

        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }

    return rgb_matrix_check_finished_leds(led_max);
}

#endif

