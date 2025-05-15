// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals
#include "verilated_vcd_c.h"
#include "Vrange__Syms.h"


//======================

void Vrange::traceChg(VerilatedVcd* vcdp, void* userthis, uint32_t code) {
    // Callback from vcd->dump()
    Vrange* t = (Vrange*)userthis;
    Vrange__Syms* __restrict vlSymsp = t->__VlSymsp;  // Setup global symbol table
    if (vlSymsp->getClearActivity()) {
        t->traceChgThis(vlSymsp, vcdp, code);
    }
}

//======================


void Vrange::traceChgThis(Vrange__Syms* __restrict vlSymsp, VerilatedVcd* vcdp, uint32_t code) {
    Vrange* __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    int c = code;
    if (0 && vcdp && c) {}  // Prevent unused
    // Body
    {
        if (VL_UNLIKELY((1U & (vlTOPp->__Vm_traceActivity 
                               | (vlTOPp->__Vm_traceActivity 
                                  >> 1U))))) {
            vlTOPp->traceChgThis__2(vlSymsp, vcdp, code);
        }
        if (VL_UNLIKELY((1U & (vlTOPp->__Vm_traceActivity 
                               | (vlTOPp->__Vm_traceActivity 
                                  >> 2U))))) {
            vlTOPp->traceChgThis__3(vlSymsp, vcdp, code);
        }
        if (VL_UNLIKELY((4U & vlTOPp->__Vm_traceActivity))) {
            vlTOPp->traceChgThis__4(vlSymsp, vcdp, code);
        }
        vlTOPp->traceChgThis__5(vlSymsp, vcdp, code);
    }
    // Final
    vlTOPp->__Vm_traceActivity = 0U;
}

void Vrange::traceChgThis__2(Vrange__Syms* __restrict vlSymsp, VerilatedVcd* vcdp, uint32_t code) {
    Vrange* __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    int c = code;
    if (0 && vcdp && c) {}  // Prevent unused
    // Body
    {
        vcdp->chgBit(c+1,(vlTOPp->range__DOT__we));
        vcdp->chgBus(c+9,(vlTOPp->range__DOT__addr),8);
    }
}

void Vrange::traceChgThis__3(Vrange__Syms* __restrict vlSymsp, VerilatedVcd* vcdp, uint32_t code) {
    Vrange* __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    int c = code;
    if (0 && vcdp && c) {}  // Prevent unused
    // Body
    {
        vcdp->chgBit(c+17,(vlTOPp->range__DOT__has_gone));
        vcdp->chgBit(c+25,(vlTOPp->range__DOT__starting_up));
        vcdp->chgBit(c+33,(vlTOPp->range__DOT__c1__DOT__already_gone));
    }
}

void Vrange::traceChgThis__4(Vrange__Syms* __restrict vlSymsp, VerilatedVcd* vcdp, uint32_t code) {
    Vrange* __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    int c = code;
    if (0 && vcdp && c) {}  // Prevent unused
    // Body
    {
        vcdp->chgBit(c+41,(vlTOPp->range__DOT__cgo));
        vcdp->chgBit(c+49,(vlTOPp->range__DOT__cdone));
        vcdp->chgBus(c+57,(vlTOPp->range__DOT__n),32);
        vcdp->chgBus(c+65,(vlTOPp->range__DOT__num),8);
        vcdp->chgBus(c+73,(vlTOPp->range__DOT__din),16);
        vcdp->chgBus(c+81,(vlTOPp->range__DOT__mem[0]),16);
        vcdp->chgBus(c+82,(vlTOPp->range__DOT__mem[1]),16);
        vcdp->chgBus(c+83,(vlTOPp->range__DOT__mem[2]),16);
        vcdp->chgBus(c+84,(vlTOPp->range__DOT__mem[3]),16);
        vcdp->chgBus(c+85,(vlTOPp->range__DOT__mem[4]),16);
        vcdp->chgBus(c+86,(vlTOPp->range__DOT__mem[5]),16);
        vcdp->chgBus(c+87,(vlTOPp->range__DOT__mem[6]),16);
        vcdp->chgBus(c+88,(vlTOPp->range__DOT__mem[7]),16);
        vcdp->chgBus(c+89,(vlTOPp->range__DOT__mem[8]),16);
        vcdp->chgBus(c+90,(vlTOPp->range__DOT__mem[9]),16);
        vcdp->chgBus(c+91,(vlTOPp->range__DOT__mem[10]),16);
        vcdp->chgBus(c+92,(vlTOPp->range__DOT__mem[11]),16);
        vcdp->chgBus(c+93,(vlTOPp->range__DOT__mem[12]),16);
        vcdp->chgBus(c+94,(vlTOPp->range__DOT__mem[13]),16);
        vcdp->chgBus(c+95,(vlTOPp->range__DOT__mem[14]),16);
        vcdp->chgBus(c+96,(vlTOPp->range__DOT__mem[15]),16);
        vcdp->chgBus(c+97,(vlTOPp->range__DOT__mem[16]),16);
        vcdp->chgBus(c+98,(vlTOPp->range__DOT__mem[17]),16);
        vcdp->chgBus(c+99,(vlTOPp->range__DOT__mem[18]),16);
        vcdp->chgBus(c+100,(vlTOPp->range__DOT__mem[19]),16);
        vcdp->chgBus(c+101,(vlTOPp->range__DOT__mem[20]),16);
        vcdp->chgBus(c+102,(vlTOPp->range__DOT__mem[21]),16);
        vcdp->chgBus(c+103,(vlTOPp->range__DOT__mem[22]),16);
        vcdp->chgBus(c+104,(vlTOPp->range__DOT__mem[23]),16);
        vcdp->chgBus(c+105,(vlTOPp->range__DOT__mem[24]),16);
        vcdp->chgBus(c+106,(vlTOPp->range__DOT__mem[25]),16);
        vcdp->chgBus(c+107,(vlTOPp->range__DOT__mem[26]),16);
        vcdp->chgBus(c+108,(vlTOPp->range__DOT__mem[27]),16);
        vcdp->chgBus(c+109,(vlTOPp->range__DOT__mem[28]),16);
        vcdp->chgBus(c+110,(vlTOPp->range__DOT__mem[29]),16);
        vcdp->chgBus(c+111,(vlTOPp->range__DOT__mem[30]),16);
        vcdp->chgBus(c+112,(vlTOPp->range__DOT__mem[31]),16);
        vcdp->chgBus(c+113,(vlTOPp->range__DOT__mem[32]),16);
        vcdp->chgBus(c+114,(vlTOPp->range__DOT__mem[33]),16);
        vcdp->chgBus(c+115,(vlTOPp->range__DOT__mem[34]),16);
        vcdp->chgBus(c+116,(vlTOPp->range__DOT__mem[35]),16);
        vcdp->chgBus(c+117,(vlTOPp->range__DOT__mem[36]),16);
        vcdp->chgBus(c+118,(vlTOPp->range__DOT__mem[37]),16);
        vcdp->chgBus(c+119,(vlTOPp->range__DOT__mem[38]),16);
        vcdp->chgBus(c+120,(vlTOPp->range__DOT__mem[39]),16);
        vcdp->chgBus(c+121,(vlTOPp->range__DOT__mem[40]),16);
        vcdp->chgBus(c+122,(vlTOPp->range__DOT__mem[41]),16);
        vcdp->chgBus(c+123,(vlTOPp->range__DOT__mem[42]),16);
        vcdp->chgBus(c+124,(vlTOPp->range__DOT__mem[43]),16);
        vcdp->chgBus(c+125,(vlTOPp->range__DOT__mem[44]),16);
        vcdp->chgBus(c+126,(vlTOPp->range__DOT__mem[45]),16);
        vcdp->chgBus(c+127,(vlTOPp->range__DOT__mem[46]),16);
        vcdp->chgBus(c+128,(vlTOPp->range__DOT__mem[47]),16);
        vcdp->chgBus(c+129,(vlTOPp->range__DOT__mem[48]),16);
        vcdp->chgBus(c+130,(vlTOPp->range__DOT__mem[49]),16);
        vcdp->chgBus(c+131,(vlTOPp->range__DOT__mem[50]),16);
        vcdp->chgBus(c+132,(vlTOPp->range__DOT__mem[51]),16);
        vcdp->chgBus(c+133,(vlTOPp->range__DOT__mem[52]),16);
        vcdp->chgBus(c+134,(vlTOPp->range__DOT__mem[53]),16);
        vcdp->chgBus(c+135,(vlTOPp->range__DOT__mem[54]),16);
        vcdp->chgBus(c+136,(vlTOPp->range__DOT__mem[55]),16);
        vcdp->chgBus(c+137,(vlTOPp->range__DOT__mem[56]),16);
        vcdp->chgBus(c+138,(vlTOPp->range__DOT__mem[57]),16);
        vcdp->chgBus(c+139,(vlTOPp->range__DOT__mem[58]),16);
        vcdp->chgBus(c+140,(vlTOPp->range__DOT__mem[59]),16);
        vcdp->chgBus(c+141,(vlTOPp->range__DOT__mem[60]),16);
        vcdp->chgBus(c+142,(vlTOPp->range__DOT__mem[61]),16);
        vcdp->chgBus(c+143,(vlTOPp->range__DOT__mem[62]),16);
        vcdp->chgBus(c+144,(vlTOPp->range__DOT__mem[63]),16);
        vcdp->chgBus(c+145,(vlTOPp->range__DOT__mem[64]),16);
        vcdp->chgBus(c+146,(vlTOPp->range__DOT__mem[65]),16);
        vcdp->chgBus(c+147,(vlTOPp->range__DOT__mem[66]),16);
        vcdp->chgBus(c+148,(vlTOPp->range__DOT__mem[67]),16);
        vcdp->chgBus(c+149,(vlTOPp->range__DOT__mem[68]),16);
        vcdp->chgBus(c+150,(vlTOPp->range__DOT__mem[69]),16);
        vcdp->chgBus(c+151,(vlTOPp->range__DOT__mem[70]),16);
        vcdp->chgBus(c+152,(vlTOPp->range__DOT__mem[71]),16);
        vcdp->chgBus(c+153,(vlTOPp->range__DOT__mem[72]),16);
        vcdp->chgBus(c+154,(vlTOPp->range__DOT__mem[73]),16);
        vcdp->chgBus(c+155,(vlTOPp->range__DOT__mem[74]),16);
        vcdp->chgBus(c+156,(vlTOPp->range__DOT__mem[75]),16);
        vcdp->chgBus(c+157,(vlTOPp->range__DOT__mem[76]),16);
        vcdp->chgBus(c+158,(vlTOPp->range__DOT__mem[77]),16);
        vcdp->chgBus(c+159,(vlTOPp->range__DOT__mem[78]),16);
        vcdp->chgBus(c+160,(vlTOPp->range__DOT__mem[79]),16);
        vcdp->chgBus(c+161,(vlTOPp->range__DOT__mem[80]),16);
        vcdp->chgBus(c+162,(vlTOPp->range__DOT__mem[81]),16);
        vcdp->chgBus(c+163,(vlTOPp->range__DOT__mem[82]),16);
        vcdp->chgBus(c+164,(vlTOPp->range__DOT__mem[83]),16);
        vcdp->chgBus(c+165,(vlTOPp->range__DOT__mem[84]),16);
        vcdp->chgBus(c+166,(vlTOPp->range__DOT__mem[85]),16);
        vcdp->chgBus(c+167,(vlTOPp->range__DOT__mem[86]),16);
        vcdp->chgBus(c+168,(vlTOPp->range__DOT__mem[87]),16);
        vcdp->chgBus(c+169,(vlTOPp->range__DOT__mem[88]),16);
        vcdp->chgBus(c+170,(vlTOPp->range__DOT__mem[89]),16);
        vcdp->chgBus(c+171,(vlTOPp->range__DOT__mem[90]),16);
        vcdp->chgBus(c+172,(vlTOPp->range__DOT__mem[91]),16);
        vcdp->chgBus(c+173,(vlTOPp->range__DOT__mem[92]),16);
        vcdp->chgBus(c+174,(vlTOPp->range__DOT__mem[93]),16);
        vcdp->chgBus(c+175,(vlTOPp->range__DOT__mem[94]),16);
        vcdp->chgBus(c+176,(vlTOPp->range__DOT__mem[95]),16);
        vcdp->chgBus(c+177,(vlTOPp->range__DOT__mem[96]),16);
        vcdp->chgBus(c+178,(vlTOPp->range__DOT__mem[97]),16);
        vcdp->chgBus(c+179,(vlTOPp->range__DOT__mem[98]),16);
        vcdp->chgBus(c+180,(vlTOPp->range__DOT__mem[99]),16);
        vcdp->chgBus(c+181,(vlTOPp->range__DOT__mem[100]),16);
        vcdp->chgBus(c+182,(vlTOPp->range__DOT__mem[101]),16);
        vcdp->chgBus(c+183,(vlTOPp->range__DOT__mem[102]),16);
        vcdp->chgBus(c+184,(vlTOPp->range__DOT__mem[103]),16);
        vcdp->chgBus(c+185,(vlTOPp->range__DOT__mem[104]),16);
        vcdp->chgBus(c+186,(vlTOPp->range__DOT__mem[105]),16);
        vcdp->chgBus(c+187,(vlTOPp->range__DOT__mem[106]),16);
        vcdp->chgBus(c+188,(vlTOPp->range__DOT__mem[107]),16);
        vcdp->chgBus(c+189,(vlTOPp->range__DOT__mem[108]),16);
        vcdp->chgBus(c+190,(vlTOPp->range__DOT__mem[109]),16);
        vcdp->chgBus(c+191,(vlTOPp->range__DOT__mem[110]),16);
        vcdp->chgBus(c+192,(vlTOPp->range__DOT__mem[111]),16);
        vcdp->chgBus(c+193,(vlTOPp->range__DOT__mem[112]),16);
        vcdp->chgBus(c+194,(vlTOPp->range__DOT__mem[113]),16);
        vcdp->chgBus(c+195,(vlTOPp->range__DOT__mem[114]),16);
        vcdp->chgBus(c+196,(vlTOPp->range__DOT__mem[115]),16);
        vcdp->chgBus(c+197,(vlTOPp->range__DOT__mem[116]),16);
        vcdp->chgBus(c+198,(vlTOPp->range__DOT__mem[117]),16);
        vcdp->chgBus(c+199,(vlTOPp->range__DOT__mem[118]),16);
        vcdp->chgBus(c+200,(vlTOPp->range__DOT__mem[119]),16);
        vcdp->chgBus(c+201,(vlTOPp->range__DOT__mem[120]),16);
        vcdp->chgBus(c+202,(vlTOPp->range__DOT__mem[121]),16);
        vcdp->chgBus(c+203,(vlTOPp->range__DOT__mem[122]),16);
        vcdp->chgBus(c+204,(vlTOPp->range__DOT__mem[123]),16);
        vcdp->chgBus(c+205,(vlTOPp->range__DOT__mem[124]),16);
        vcdp->chgBus(c+206,(vlTOPp->range__DOT__mem[125]),16);
        vcdp->chgBus(c+207,(vlTOPp->range__DOT__mem[126]),16);
        vcdp->chgBus(c+208,(vlTOPp->range__DOT__mem[127]),16);
        vcdp->chgBus(c+209,(vlTOPp->range__DOT__mem[128]),16);
        vcdp->chgBus(c+210,(vlTOPp->range__DOT__mem[129]),16);
        vcdp->chgBus(c+211,(vlTOPp->range__DOT__mem[130]),16);
        vcdp->chgBus(c+212,(vlTOPp->range__DOT__mem[131]),16);
        vcdp->chgBus(c+213,(vlTOPp->range__DOT__mem[132]),16);
        vcdp->chgBus(c+214,(vlTOPp->range__DOT__mem[133]),16);
        vcdp->chgBus(c+215,(vlTOPp->range__DOT__mem[134]),16);
        vcdp->chgBus(c+216,(vlTOPp->range__DOT__mem[135]),16);
        vcdp->chgBus(c+217,(vlTOPp->range__DOT__mem[136]),16);
        vcdp->chgBus(c+218,(vlTOPp->range__DOT__mem[137]),16);
        vcdp->chgBus(c+219,(vlTOPp->range__DOT__mem[138]),16);
        vcdp->chgBus(c+220,(vlTOPp->range__DOT__mem[139]),16);
        vcdp->chgBus(c+221,(vlTOPp->range__DOT__mem[140]),16);
        vcdp->chgBus(c+222,(vlTOPp->range__DOT__mem[141]),16);
        vcdp->chgBus(c+223,(vlTOPp->range__DOT__mem[142]),16);
        vcdp->chgBus(c+224,(vlTOPp->range__DOT__mem[143]),16);
        vcdp->chgBus(c+225,(vlTOPp->range__DOT__mem[144]),16);
        vcdp->chgBus(c+226,(vlTOPp->range__DOT__mem[145]),16);
        vcdp->chgBus(c+227,(vlTOPp->range__DOT__mem[146]),16);
        vcdp->chgBus(c+228,(vlTOPp->range__DOT__mem[147]),16);
        vcdp->chgBus(c+229,(vlTOPp->range__DOT__mem[148]),16);
        vcdp->chgBus(c+230,(vlTOPp->range__DOT__mem[149]),16);
        vcdp->chgBus(c+231,(vlTOPp->range__DOT__mem[150]),16);
        vcdp->chgBus(c+232,(vlTOPp->range__DOT__mem[151]),16);
        vcdp->chgBus(c+233,(vlTOPp->range__DOT__mem[152]),16);
        vcdp->chgBus(c+234,(vlTOPp->range__DOT__mem[153]),16);
        vcdp->chgBus(c+235,(vlTOPp->range__DOT__mem[154]),16);
        vcdp->chgBus(c+236,(vlTOPp->range__DOT__mem[155]),16);
        vcdp->chgBus(c+237,(vlTOPp->range__DOT__mem[156]),16);
        vcdp->chgBus(c+238,(vlTOPp->range__DOT__mem[157]),16);
        vcdp->chgBus(c+239,(vlTOPp->range__DOT__mem[158]),16);
        vcdp->chgBus(c+240,(vlTOPp->range__DOT__mem[159]),16);
        vcdp->chgBus(c+241,(vlTOPp->range__DOT__mem[160]),16);
        vcdp->chgBus(c+242,(vlTOPp->range__DOT__mem[161]),16);
        vcdp->chgBus(c+243,(vlTOPp->range__DOT__mem[162]),16);
        vcdp->chgBus(c+244,(vlTOPp->range__DOT__mem[163]),16);
        vcdp->chgBus(c+245,(vlTOPp->range__DOT__mem[164]),16);
        vcdp->chgBus(c+246,(vlTOPp->range__DOT__mem[165]),16);
        vcdp->chgBus(c+247,(vlTOPp->range__DOT__mem[166]),16);
        vcdp->chgBus(c+248,(vlTOPp->range__DOT__mem[167]),16);
        vcdp->chgBus(c+249,(vlTOPp->range__DOT__mem[168]),16);
        vcdp->chgBus(c+250,(vlTOPp->range__DOT__mem[169]),16);
        vcdp->chgBus(c+251,(vlTOPp->range__DOT__mem[170]),16);
        vcdp->chgBus(c+252,(vlTOPp->range__DOT__mem[171]),16);
        vcdp->chgBus(c+253,(vlTOPp->range__DOT__mem[172]),16);
        vcdp->chgBus(c+254,(vlTOPp->range__DOT__mem[173]),16);
        vcdp->chgBus(c+255,(vlTOPp->range__DOT__mem[174]),16);
        vcdp->chgBus(c+256,(vlTOPp->range__DOT__mem[175]),16);
        vcdp->chgBus(c+257,(vlTOPp->range__DOT__mem[176]),16);
        vcdp->chgBus(c+258,(vlTOPp->range__DOT__mem[177]),16);
        vcdp->chgBus(c+259,(vlTOPp->range__DOT__mem[178]),16);
        vcdp->chgBus(c+260,(vlTOPp->range__DOT__mem[179]),16);
        vcdp->chgBus(c+261,(vlTOPp->range__DOT__mem[180]),16);
        vcdp->chgBus(c+262,(vlTOPp->range__DOT__mem[181]),16);
        vcdp->chgBus(c+263,(vlTOPp->range__DOT__mem[182]),16);
        vcdp->chgBus(c+264,(vlTOPp->range__DOT__mem[183]),16);
        vcdp->chgBus(c+265,(vlTOPp->range__DOT__mem[184]),16);
        vcdp->chgBus(c+266,(vlTOPp->range__DOT__mem[185]),16);
        vcdp->chgBus(c+267,(vlTOPp->range__DOT__mem[186]),16);
        vcdp->chgBus(c+268,(vlTOPp->range__DOT__mem[187]),16);
        vcdp->chgBus(c+269,(vlTOPp->range__DOT__mem[188]),16);
        vcdp->chgBus(c+270,(vlTOPp->range__DOT__mem[189]),16);
        vcdp->chgBus(c+271,(vlTOPp->range__DOT__mem[190]),16);
        vcdp->chgBus(c+272,(vlTOPp->range__DOT__mem[191]),16);
        vcdp->chgBus(c+273,(vlTOPp->range__DOT__mem[192]),16);
        vcdp->chgBus(c+274,(vlTOPp->range__DOT__mem[193]),16);
        vcdp->chgBus(c+275,(vlTOPp->range__DOT__mem[194]),16);
        vcdp->chgBus(c+276,(vlTOPp->range__DOT__mem[195]),16);
        vcdp->chgBus(c+277,(vlTOPp->range__DOT__mem[196]),16);
        vcdp->chgBus(c+278,(vlTOPp->range__DOT__mem[197]),16);
        vcdp->chgBus(c+279,(vlTOPp->range__DOT__mem[198]),16);
        vcdp->chgBus(c+280,(vlTOPp->range__DOT__mem[199]),16);
        vcdp->chgBus(c+281,(vlTOPp->range__DOT__mem[200]),16);
        vcdp->chgBus(c+282,(vlTOPp->range__DOT__mem[201]),16);
        vcdp->chgBus(c+283,(vlTOPp->range__DOT__mem[202]),16);
        vcdp->chgBus(c+284,(vlTOPp->range__DOT__mem[203]),16);
        vcdp->chgBus(c+285,(vlTOPp->range__DOT__mem[204]),16);
        vcdp->chgBus(c+286,(vlTOPp->range__DOT__mem[205]),16);
        vcdp->chgBus(c+287,(vlTOPp->range__DOT__mem[206]),16);
        vcdp->chgBus(c+288,(vlTOPp->range__DOT__mem[207]),16);
        vcdp->chgBus(c+289,(vlTOPp->range__DOT__mem[208]),16);
        vcdp->chgBus(c+290,(vlTOPp->range__DOT__mem[209]),16);
        vcdp->chgBus(c+291,(vlTOPp->range__DOT__mem[210]),16);
        vcdp->chgBus(c+292,(vlTOPp->range__DOT__mem[211]),16);
        vcdp->chgBus(c+293,(vlTOPp->range__DOT__mem[212]),16);
        vcdp->chgBus(c+294,(vlTOPp->range__DOT__mem[213]),16);
        vcdp->chgBus(c+295,(vlTOPp->range__DOT__mem[214]),16);
        vcdp->chgBus(c+296,(vlTOPp->range__DOT__mem[215]),16);
        vcdp->chgBus(c+297,(vlTOPp->range__DOT__mem[216]),16);
        vcdp->chgBus(c+298,(vlTOPp->range__DOT__mem[217]),16);
        vcdp->chgBus(c+299,(vlTOPp->range__DOT__mem[218]),16);
        vcdp->chgBus(c+300,(vlTOPp->range__DOT__mem[219]),16);
        vcdp->chgBus(c+301,(vlTOPp->range__DOT__mem[220]),16);
        vcdp->chgBus(c+302,(vlTOPp->range__DOT__mem[221]),16);
        vcdp->chgBus(c+303,(vlTOPp->range__DOT__mem[222]),16);
        vcdp->chgBus(c+304,(vlTOPp->range__DOT__mem[223]),16);
        vcdp->chgBus(c+305,(vlTOPp->range__DOT__mem[224]),16);
        vcdp->chgBus(c+306,(vlTOPp->range__DOT__mem[225]),16);
        vcdp->chgBus(c+307,(vlTOPp->range__DOT__mem[226]),16);
        vcdp->chgBus(c+308,(vlTOPp->range__DOT__mem[227]),16);
        vcdp->chgBus(c+309,(vlTOPp->range__DOT__mem[228]),16);
        vcdp->chgBus(c+310,(vlTOPp->range__DOT__mem[229]),16);
        vcdp->chgBus(c+311,(vlTOPp->range__DOT__mem[230]),16);
        vcdp->chgBus(c+312,(vlTOPp->range__DOT__mem[231]),16);
        vcdp->chgBus(c+313,(vlTOPp->range__DOT__mem[232]),16);
        vcdp->chgBus(c+314,(vlTOPp->range__DOT__mem[233]),16);
        vcdp->chgBus(c+315,(vlTOPp->range__DOT__mem[234]),16);
        vcdp->chgBus(c+316,(vlTOPp->range__DOT__mem[235]),16);
        vcdp->chgBus(c+317,(vlTOPp->range__DOT__mem[236]),16);
        vcdp->chgBus(c+318,(vlTOPp->range__DOT__mem[237]),16);
        vcdp->chgBus(c+319,(vlTOPp->range__DOT__mem[238]),16);
        vcdp->chgBus(c+320,(vlTOPp->range__DOT__mem[239]),16);
        vcdp->chgBus(c+321,(vlTOPp->range__DOT__mem[240]),16);
        vcdp->chgBus(c+322,(vlTOPp->range__DOT__mem[241]),16);
        vcdp->chgBus(c+323,(vlTOPp->range__DOT__mem[242]),16);
        vcdp->chgBus(c+324,(vlTOPp->range__DOT__mem[243]),16);
        vcdp->chgBus(c+325,(vlTOPp->range__DOT__mem[244]),16);
        vcdp->chgBus(c+326,(vlTOPp->range__DOT__mem[245]),16);
        vcdp->chgBus(c+327,(vlTOPp->range__DOT__mem[246]),16);
        vcdp->chgBus(c+328,(vlTOPp->range__DOT__mem[247]),16);
        vcdp->chgBus(c+329,(vlTOPp->range__DOT__mem[248]),16);
        vcdp->chgBus(c+330,(vlTOPp->range__DOT__mem[249]),16);
        vcdp->chgBus(c+331,(vlTOPp->range__DOT__mem[250]),16);
        vcdp->chgBus(c+332,(vlTOPp->range__DOT__mem[251]),16);
        vcdp->chgBus(c+333,(vlTOPp->range__DOT__mem[252]),16);
        vcdp->chgBus(c+334,(vlTOPp->range__DOT__mem[253]),16);
        vcdp->chgBus(c+335,(vlTOPp->range__DOT__mem[254]),16);
        vcdp->chgBus(c+336,(vlTOPp->range__DOT__mem[255]),16);
        vcdp->chgBus(c+2129,(vlTOPp->range__DOT__c1__DOT__dout),32);
    }
}

void Vrange::traceChgThis__5(Vrange__Syms* __restrict vlSymsp, VerilatedVcd* vcdp, uint32_t code) {
    Vrange* __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    int c = code;
    if (0 && vcdp && c) {}  // Prevent unused
    // Body
    {
        vcdp->chgBit(c+2137,(vlTOPp->clk));
        vcdp->chgBit(c+2145,(vlTOPp->go));
        vcdp->chgBus(c+2153,(vlTOPp->start),32);
        vcdp->chgBit(c+2161,(vlTOPp->done));
        vcdp->chgBit(c+2169,(vlTOPp->running));
        vcdp->chgBit(c+2177,(vlTOPp->ogo));
        vcdp->chgBus(c+2185,(vlTOPp->ostart),32);
        vcdp->chgBit(c+2193,(vlTOPp->owe));
        vcdp->chgBus(c+2201,(vlTOPp->ofdin),16);
        vcdp->chgBus(c+2209,(vlTOPp->ofdinaddr),8);
        vcdp->chgBus(c+2217,(vlTOPp->onum),8);
        vcdp->chgBus(c+2225,(vlTOPp->count),16);
    }
}
