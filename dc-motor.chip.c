#include "wokwi-api.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  pin_t m_plus;
  pin_t m_minus;
  int last_state; // 0 = STOP, 1 = CW, 2 = CCW
} motor_state_t;

static void update_motor(motor_state_t *motor) {
  int p = pin_read(motor->m_plus);
  int m = pin_read(motor->m_minus);
  int state = 0;

  if (p == HIGH && m == LOW) {
    state = 1; // Direction 1 (CW)
  } else if (p == LOW && m == HIGH) {
    state = 2; // Direction 2 (CCW)
  }

  if (state != motor->last_state) {
    motor->last_state = state;
    if (state == 1) {
      printf("[Fan Motor] Spinning CW (Direction 1)\n");
    } else if (state == 2) {
      printf("[Fan Motor] Spinning CCW (Direction 2)\n");
    } else {
      printf("[Fan Motor] STOPPED\n");
    }
  }
}

static void on_pin_change(void *user_data, pin_t pin, uint32_t value) {
  update_motor((motor_state_t *)user_data);
}

void chip_init(void) {
  motor_state_t *motor = malloc(sizeof(motor_state_t));
  motor->m_plus = pin_init("M+", INPUT);
  motor->m_minus = pin_init("M-", INPUT);
  motor->last_state = -1;

  const pin_watch_config_t watch_cfg = {
    .edge = BOTH,
    .pin_change = on_pin_change,
    .user_data = motor,
  };

  pin_watch(motor->m_plus, &watch_cfg);
  pin_watch(motor->m_minus, &watch_cfg);

  update_motor(motor);
}