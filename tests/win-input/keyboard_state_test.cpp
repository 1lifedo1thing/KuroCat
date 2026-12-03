#include "../../windows/src/KeyboardState.hpp"
#include <cassert>
#include <iostream>
using Model = wininput::KeyboardState<int>;
struct Test {
    Model m; int presses = 0;
    void e(bool raw, bool down, unsigned tick, double received, uintptr_t device = 1) {
        bool was = m.active(1);
        m.event(1, raw, device, down, 30, 65, tick, received);
        if (m.active(1) && !was) ++presses;
    }
};
int main() {
    { // Physical E remapped to F: raw and hook must share the mapped gesture.
      const std::vector<uint32_t> mapping{(0x12u << 16) | 0x21u};
      assert(wininput::remapScan(0x12, mapping) == 0x21);
      assert(wininput::remapScan(0x20, mapping) == 0x20);
      Model m; m.event(2, true, 1, true, wininput::remapScan(0x12, mapping), 70, 100, 1);
      m.event(2, false, 0, true, 0x21, 70, 100, 1.01);
      assert(m.active(2) && !m.active(1));
      m.event(2, true, 1, false, 0x21, 70, 110, 1.02);
      m.event(2, false, 0, false, 0x21, 70, 110, 1.03);
      assert(!m.active(2));
    }
    { Test t;
      t.e(false,true,100,1); t.e(false,false,110,1.01);
      t.e(true,true,100,1.1); t.e(true,false,110,1.11);
      assert(t.presses == 1 && !t.m.active(1)); }
    { Test t;
      t.e(true,true,100,1); t.e(false,true,100,1.01);
      t.e(false,false,110,1.02); t.e(true,true,100,1.03);
      assert(t.presses == 1 && t.m.active(1));
      t.e(true,false,110,1.04); assert(!t.m.active(1)); }
    for (bool raw : {false,true}) {
      Test t; t.e(raw,true,100,1); t.e(raw,false,101,1.001);
      t.e(raw,true,102,1.002); t.e(raw,false,103,1.003);
      assert(t.presses == 2 && !t.m.active(1));
    }
    { Test t; t.e(true,true,100,1,1); t.e(true,true,100,1,2);
      t.m.removeDevice(1,1.01); assert(t.m.active(1));
      t.m.removeDevice(2,1.02); assert(!t.m.active(1));
      t.m.poll(1,true,1.03); assert(!t.m.active(1));
      t.e(false,true,100,1.04); assert(t.presses == 1); }
    { Test t; t.e(true,true,100,1); t.e(true,false,110,1.01);
      t.m.poll(1,true,1.02); assert(!t.m.active(1));
      t.m.poll(1,true,1.2); assert(t.m.active(1));
      t.m.poll(1,false,1.3); assert(!t.m.active(1)); }
    { Test t; t.e(false,true,100,1); t.e(true,true,100,1.05);
      t.e(false,false,110,1.06); assert(t.m.active(1) && t.presses == 1);
      t.e(true,false,110,1.07); assert(!t.m.active(1));
      t.m.reset(); assert(!t.m.active(1)); }
    { Test t;
      t.e(true,true,100,1); t.e(true,false,101,1.001);
      t.e(true,true,104,1.004); t.e(true,false,105,1.005);
      t.e(false,true,100,1.04); t.e(false,false,101,1.041);
      t.e(false,true,104,1.044); t.e(false,false,105,1.045);
      assert(t.presses == 2 && !t.m.active(1)); }
    assert(!wininput::validPacket(0xff,65));
    assert(!wininput::validPacket(30,0xff));
    assert(!wininput::validPacket(30,0x100));
    assert(wininput::validPacket(30,65));
    assert(wininput::normalizeScan(0x11d,true,false) == 0xe01d);
    assert(wininput::normalizeScan(0x45,true,true) == 0xe145);
    std::cout << "win-input lifecycle tests passed\n";
}
