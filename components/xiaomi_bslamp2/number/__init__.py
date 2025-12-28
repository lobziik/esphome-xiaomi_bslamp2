"""Xiaomi Bedside Lamp 2 Color Temperature Number Component.

Provides a number entity for controlling the light color temperature
via the ESPHome web UI or Home Assistant.
"""

import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import number
from esphome.const import (
    CONF_ID,
    CONF_MIN_VALUE,
    CONF_MAX_VALUE,
    CONF_STEP,
    ENTITY_CATEGORY_CONFIG,
)
from .. import bslamp2_ns, CODEOWNERS
from ..light import XiaomiBslamp2LightOutput, XiaomiBslamp2LightState

__all__ = ["CODEOWNERS"]

DEPENDENCIES = ["xiaomi_bslamp2"]

CONF_LIGHT_ID = "light_id"
CONF_OUTPUT_ID = "output_id"

MIRED_MIN = 153
MIRED_MAX = 588

XiaomiBslamp2ColorTemperatureNumber = bslamp2_ns.class_(
    "XiaomiBslamp2ColorTemperatureNumber", number.Number, cg.Component
)

CONFIG_SCHEMA = (
    number.number_schema(
        XiaomiBslamp2ColorTemperatureNumber,
        unit_of_measurement="mireds",
        entity_category=ENTITY_CATEGORY_CONFIG,
    )
    .extend(
        {
            cv.GenerateID(): cv.declare_id(XiaomiBslamp2ColorTemperatureNumber),
            cv.GenerateID(CONF_LIGHT_ID): cv.use_id(XiaomiBslamp2LightState),
            cv.GenerateID(CONF_OUTPUT_ID): cv.use_id(XiaomiBslamp2LightOutput),
            cv.Optional(CONF_MIN_VALUE, default=MIRED_MIN): cv.int_range(
                min=MIRED_MIN, max=MIRED_MAX
            ),
            cv.Optional(CONF_MAX_VALUE, default=MIRED_MAX): cv.int_range(
                min=MIRED_MIN, max=MIRED_MAX
            ),
            cv.Optional(CONF_STEP, default=1): cv.positive_int,
        }
    )
    .extend(cv.COMPONENT_SCHEMA)
)


async def to_code(config):
    """Generate C++ code for the color temperature number component."""
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await number.register_number(
        var,
        config,
        min_value=config[CONF_MIN_VALUE],
        max_value=config[CONF_MAX_VALUE],
        step=config[CONF_STEP],
    )

    light_var = await cg.get_variable(config[CONF_LIGHT_ID])
    cg.add(var.set_light_state(light_var))

    output_var = await cg.get_variable(config[CONF_OUTPUT_ID])
    cg.add(var.set_output(output_var))
