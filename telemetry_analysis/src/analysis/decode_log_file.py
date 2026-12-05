from enum import StrEnum, IntEnum, auto
from typing import Literal, TypedDict

type FloatVec3D = tuple[float, float, float]


# NOTE: ensure that the order is same in firmware defn as here
class EncodedLogType(IntEnum):
    I2C = 0
    GPS = auto()
    LOG = auto()
    ERR = auto()

class DecodedLogType(Str):
