#include "instruction_interactor.h"
#include "logical_instruction.h"
#include "arithmetic_instruction.h"
#include "branching_instruction.h"

Register_Enum get_destination_register(uint8_t opcode) { // TODO EXTRACT???
    uint8_t higher_nibble = (opcode >> 4) % 4;
    uint8_t lower_nibble = opcode & 0xF;

    if (higher_nibble == 0 && lower_nibble <= 0x7) {
        return REG_B;
    } else if (higher_nibble == 0 && lower_nibble > 0x7) {
        return REG_C;
    } else if (higher_nibble == 1 && lower_nibble <= 0x7) {
        return REG_D;
    } else if (higher_nibble == 1 && lower_nibble > 0x7) {
        return REG_E;
    } else if (higher_nibble == 2 && lower_nibble <= 0x7) {
        return REG_H;
    } else if (higher_nibble == 2 && lower_nibble > 0x7) {
        return REG_L;
    } else if (higher_nibble == 3 && lower_nibble <= 0x7) {
        return REG_M;
    } else if (higher_nibble == 3 && lower_nibble > 0x7) {
        return REG_A;
    }
    return 0;
}

Register_Enum get_source_register(uint8_t opcode) {
    switch ((opcode & 0xF) % 8) {
    case 0:
        return REG_B;
    case 1:
        return REG_C;
    case 2:
        return REG_D;
    case 3:
        return REG_E;
    case 4:
        return REG_H;
    case 5:
        return REG_L;
    case 6:
        return REG_M;
    case 7:
        return REG_A;
    }
    return 0;
}

bool decode_execute_instruction(uint8_t opcode, int machine_cycle) {
    switch (opcode) {
    case 0x00:
    case 0x10:
    case 0x20:
    case 0x30:
    case 0x08:
    case 0x18:
    case 0x28:
    case 0x38:
        return true;
    case 0x01:
        lxi(PAIR_B);
        break;
    case 0x11:
        lxi(PAIR_D);
        break;
    case 0x21:
        lxi(PAIR_H);
        break;
    case 0x31:
        lxi(PAIR_SP);
        break;
    case 0x02:
        stax(PAIR_B);
        break;
    case 0x12:
        stax(PAIR_D);
        break;
    case 0x22:
        shld();
        break;
    case 0x32:
        sta();
        break;
    case 0x03:
        inx(PAIR_B);
        break;
    case 0x13:
        inx(PAIR_D);
        break;
    case 0x23:
        inx(PAIR_H);
        break;
    case 0x33:
        inx(PAIR_SP);
        break;
    case 0x04:
    case 0x0C:
    case 0x14:
    case 0x1C:
    case 0x24:
    case 0x2C:
    case 0x34:
    case 0x3C:
        inr(get_destination_register(opcode));
        break;
    case 0x05:
    case 0x0D:
    case 0x15:
    case 0x1D:
    case 0x25:
    case 0x2D:
    case 0x35:
    case 0x3D:
        dcr(get_destination_register(opcode));
        break;
    case 0x0B:
        dcx(PAIR_B);
        break;
    case 0x1B:
        dcx(PAIR_D);
        break;
    case 0x2B:
        dcx(PAIR_H);
        break;
    case 0x3B:
        dcx(PAIR_SP);
        break;
    case 0x06:
    case 0x0E:
    case 0x16:
    case 0x1E:
    case 0x26:
    case 0x2E:
    case 0x36:
    case 0x3E:
        mvi(get_destination_register(opcode));
        break;
    case 0x07:
        rlc();
        break;
    case 0x17:
        ral();
        break;
    case 0x27:
        daa();
        break;
    case 0x37:
        stc();
        break;
    case 0x0F:
        rrc();
        break;
    case 0x1F:
        rar();
        break;
    case 0x2F:
        cma();
        break;
    case 0x3F:
        cmc();
        break;
    case 0x09:
        dad(PAIR_B);
        break;
    case 0x19:
        dad(PAIR_D);
        break;
    case 0x29:
        dad(PAIR_H);
        break;
    case 0x39:
        dad(PAIR_SP);
        break;
    case 0x0A:
        ldax(PAIR_B);
        break;
    case 0x1A:
        ldax(PAIR_D);
        break;
    case 0x2A:
        lhld();
        break;
    case 0x3A:
        lda();
        break;
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
    case 0x4F:
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
    case 0x55:
    case 0x56:
    case 0x57:
    case 0x58:
    case 0x59:
    case 0x5A:
    case 0x5B:
    case 0x5C:
    case 0x5D:
    case 0x5E:
    case 0x5F:
    case 0x60:
    case 0x61:
    case 0x62:
    case 0x63:
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
    case 0x6A:
    case 0x6B:
    case 0x6C:
    case 0x6D:
    case 0x6E:
    case 0x6F:
    case 0x70:
    case 0x71:
    case 0x72:
    case 0x73:
    case 0x74:
    case 0x75:
    case 0x77:
    case 0x78:
    case 0x79:
    case 0x7A:
    case 0x7B:
    case 0x7C:
    case 0x7D:
    case 0x7E:
    case 0x7F:
        mov(get_destination_register(opcode), get_source_register(opcode));
        break;
    case 0x76:
        hlt();
        break;
    case 0x80:
    case 0x81:
    case 0x82:
    case 0x83:
    case 0x84:
    case 0x85:
    case 0x86:
    case 0x87:
        add(get_source_register(opcode));
        break;
    case 0x88:
    case 0x89:
    case 0x8A:
    case 0x8B:
    case 0x8C:
    case 0x8D:
    case 0x8E:
    case 0x8F:
        adc(get_source_register(opcode));
        break;
    case 0x90:
    case 0x91:
    case 0x92:
    case 0x93:
    case 0x94:
    case 0x95:
    case 0x96:
    case 0x97:
        sub(get_source_register(opcode));
        break;
    case 0x98:
    case 0x99:
    case 0x9A:
    case 0x9B:
    case 0x9C:
    case 0x9D:
    case 0x9E:
    case 0x9F:
        sbb(get_source_register(opcode));
        break;
    case 0xA0:
    case 0xA1:
    case 0xA2:
    case 0xA3:
    case 0xA4:
    case 0xA5:
    case 0xA6:
    case 0xA7:
        ana(get_source_register(opcode));
        break;
    case 0xA8:
    case 0xA9:
    case 0xAA:
    case 0xAB:
    case 0xAC:
    case 0xAD:
    case 0xAE:
    case 0xAF:
        xra(get_source_register(opcode));
        break;
    case 0xB0:
    case 0xB1:
    case 0xB2:
    case 0xB3:
    case 0xB4:
    case 0xB5:
    case 0xB6:
    case 0xB7:
        ora(get_source_register(opcode));
        break;
    case 0xB8:
    case 0xB9:
    case 0xBA:
    case 0xBB:
    case 0xBC:
    case 0xBD:
    case 0xBE:
    case 0xBF:
        cmp(get_source_register(opcode));
        break;
    case 0xC0:
        ret_conditional(COND_NOT_ZERO);
        break;
    case 0xC8:
        ret_conditional(COND_ZERO);
        break;
    case 0xD0:
        ret_conditional(COND_NO_CARRY);
        break;
    case 0xD8:
        ret_conditional(COND_CARRY);
        break;
    case 0xE0:
        ret_conditional(COND_PARITY_ODD);
        break;
    case 0xE8:
        ret_conditional(COND_PARITY_EVEN);
        break;
    case 0xF0:
        ret_conditional(COND_POSITIVE);
        break;
    case 0xF8:
        ret_conditional(COND_MINUS);
        break;
    case 0xC1:
        pop(PAIR_B);
        break;
    case 0xD1:
        pop(PAIR_D);
        break;
    case 0xE1:
        pop(PAIR_H);
        break;
    case 0xF1:
        pop(PAIR_PSW);
        break;
    case 0xC2:
        jmp_conditional(COND_NOT_ZERO);
        break;
    case 0xD2:
        jmp_conditional(COND_NO_CARRY);
        break;
    case 0xE2:
        jmp_conditional(COND_PARITY_ODD);
        break;
    case 0xF2:
        jmp_conditional(COND_POSITIVE);
        break;
    case 0xCA:
        jmp_conditional(COND_ZERO);
        break;
    case 0xDA:
        jmp_conditional(COND_CARRY);
        break;
    case 0xEA:
        jmp_conditional(COND_PARITY_EVEN);
        break;
    case 0xFA:
        jmp_conditional(COND_MINUS);
        break;
    case 0xCB:
    case 0xC3:
        jmp();
        break;
    case 0xD3:
        out();
        break;
    case 0xE3:
        xthl();
        break;
    case 0xF3:
        // TODO IMPLEMENT
        return true;
    case 0xC4:
        call_conditional(COND_NOT_ZERO);
        break;
    case 0xD4:
        call_conditional(COND_NO_CARRY);
        break;
    case 0xE4:
        call_conditional(COND_PARITY_ODD);
        break;
    case 0xF4:
        call_conditional(COND_POSITIVE);
        break;
    case 0xCC:
        call_conditional(COND_ZERO);
        break;
    case 0xDC:
        call_conditional(COND_CARRY);
        break;
    case 0xEC:
        call_conditional(COND_PARITY_EVEN);
        break;
    case 0xFC:
        call_conditional(COND_MINUS);
        break;
    case 0xC5:
        push(PAIR_B);
        break;
    case 0xD5:
        push(PAIR_D);
        break;
    case 0xE5:
        push(PAIR_H);
        break;
    case 0xF5:
        push(PAIR_PSW);
        break;
    case 0xC6:
        adi();
        break;
    case 0xD6:
        sui();
        break;
    case 0xE6:
        ani();
        break;
    case 0xF6:
        ori();
        break;
    case 0xCE:
        aci();
        break;
    case 0xDE:
        sbi();
        break;
    case 0xEE:
        xri();
        break;
    case 0xFE:
        cpi();
        break;
    case 0xC7:
        rst(0);
        break;
    case 0xD7:
        rst(2);
        break;
    case 0xE7:
        rst(4);
        break;
    case 0xF7:
        rst(6);
        break;
    case 0xCF:
        rst(1);
        break;
    case 0xDF:
        rst(3);
        break;
    case 0xEF:
        rst(5);
        break;
    case 0xFF:
        rst(7);
        break;
    case 0xC9:
    case 0xD9:
        ret();
        break;
    case 0xE9:
        pchl();
        break;
    case 0xF9:
        sphl();
        break;
    case 0xDB:
        in();
        break;
    case 0xEB:
        xchg();
        break;
        // TODO Implement
    case 0xFB:
        return true;
    case 0xCD:
    case 0xDD:
    case 0xED:
    case 0xFD:
        call();
        break;
    }
    return true;
}
