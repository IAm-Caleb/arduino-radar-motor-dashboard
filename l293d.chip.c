#include "wokwi-api.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  pin_t en1;
  pin_t in1;
  pin_t in2;
  pin_t out1;
  pin_t out2;
} chip_state_t;

static void update_outputs(chip_state_t *chip) {
  int en = pin_read(chip->en1);
  int i1 = pin_read(chip->in1);
  int i2 = pin_read(chip->in2);

  if (en == HIGH && i1 != i2) {
    pin_write(chip->out1, i1);
    pin_write(chip->out2, i2);
  } else {
    pin_write(chip->out1, LOW);
    pin_write(chip->out2, LOW);
  }
}

static void on_pin_change(void *user_data, pin_t pin, uint32_t value) {
  update_outputs((chip_state_t *)user_data);
}

void chip_init(void) {
  chip_state_t *chip = malloc(sizeof(chip_state_t));
  chip->en1  = pin_init("EN1", INPUT);
  chip->in1  = pin_init("IN1", INPUT);
  chip->in2  = pin_init("IN2", INPUT);
  chip->out1 = pin_init("OUT1", OUTPUT);
  chip->out2 = pin_init("OUT2", OUTPUT);

  const pin_watch_config_t watch_cfg = {
    .edge = BOTH,
    .pin_change = on_pin_change,
    .user_data = chip,
  };

  pin_watch(chip->en1, &watch_cfg);
  pin_watch(chip->in1, &watch_cfg);
  pin_watch(chip->in2, &watch_cfg);

  update_outputs(chip);
}