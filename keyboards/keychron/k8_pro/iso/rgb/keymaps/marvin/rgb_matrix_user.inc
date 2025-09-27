RGB_MATRIX_EFFECT(vim_color)
RGB_MATRIX_EFFECT(breathing_rainbow)

#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS

static bool vim_color(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    for (uint8_t i = led_min; i < led_max; i++) {
        rgb_matrix_set_color(i, i, i, i);
    }
    return rgb_matrix_check_finished_leds(led_max);
}

// Breathing rainbow effect with global state
static uint8_t breathing_counter;

static void breathing_rainbow_init(effect_params_t* params) {
    breathing_counter = 0;
}

static bool breathing_rainbow_run(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);

    // Create breathing effect with rainbow colors
    uint8_t brightness = sin8(breathing_counter) / 2 + 128;
    uint8_t hue        = (breathing_counter / 4) % 255;

    for (uint8_t i = led_min; i < led_max; i++) {
        HSV hsv = {hue, 255, brightness};
        RGB rgb = hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }

    breathing_counter += 2;
    return rgb_matrix_check_finished_leds(led_max);
}

static bool breathing_rainbow(effect_params_t* params) {
    if (params->init) breathing_rainbow_init(params);
    return breathing_rainbow_run(params);
}

#endif // RGB_MATRIX_CUSTOM_EFFECT_IMPLS
