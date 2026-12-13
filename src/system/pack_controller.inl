#define PRESSURE_BIT(i) ((PAD.analog[i] > 0) << (i))
    PACKET[0] = 0;
    PACKET[1] = 0x70;
    PACKET[2] = (PRESSURE_BIT(0) | PRESSURE_BIT(1) | PRESSURE_BIT(2) | PRESSURE_BIT(3) |
                 PRESSURE_BIT(4) | PRESSURE_BIT(5) | PRESSURE_BIT(6) | PRESSURE_BIT(7)) ^ 0xff;
    PACKET[3] = PAD.buttons ^ 0xff;
    stickAxis = PAD.rightX + 32768;
    PACKET[4] = stickAxis * 255 / 65535;
    stickAxis = -(PAD.rightY - 32767);
    PACKET[5] = stickAxis * 255 / 65535;
    stickAxis = PAD.leftX + 32768;
    PACKET[6] = stickAxis * 255 / 65535;
    stickAxis = -(PAD.leftY - 32767);
    PACKET[7] = stickAxis * 255 / 65535;
    PACKET[8] = 0;
    PACKET[9] = 0;
    PACKET[10] = 0;
    PACKET[11] = 0;
    PACKET[12] = 0;
    PACKET[13] = 0;
    PACKET[14] = 0;
    PACKET[15] = 0;
    PACKET[16] = 0;
    PACKET[17] = 0;
    PACKET[18] = 0;
    PACKET[19] = 0;
#undef PRESSURE_BIT
#undef PACKET
#undef PAD
