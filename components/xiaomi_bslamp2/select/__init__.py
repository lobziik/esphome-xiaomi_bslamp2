"""Xiaomi Bedside Lamp 2 Preset Select Component.

Provides a select entity for choosing and activating light presets
via the ESPHome web UI or Home Assistant.
"""

import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import select
from esphome.const import CONF_ID
from .. import bslamp2_ns, CODEOWNERS
from ..light import PresetsContainer, CONF_PRESETS_ID

__all__ = ["CODEOWNERS"]

DEPENDENCIES = ["xiaomi_bslamp2"]

XiaomiBslamp2PresetSelect = bslamp2_ns.class_(
    "XiaomiBslamp2PresetSelect", select.Select, cg.Component
)

CONFIG_SCHEMA = (
    select.select_schema(XiaomiBslamp2PresetSelect)
    .extend(
        {
            cv.GenerateID(): cv.declare_id(XiaomiBslamp2PresetSelect),
            cv.GenerateID(CONF_PRESETS_ID): cv.use_id(PresetsContainer),
        }
    )
    .extend(cv.COMPONENT_SCHEMA)
)


async def to_code(config):
    """Generate C++ code for the preset select component."""
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await select.register_select(var, config, options=[])

    presets_var = await cg.get_variable(config[CONF_PRESETS_ID])
    cg.add(var.set_presets(presets_var))
