#include "daisy_seed.h"

//start at pin D0, then connect all wires up to pin_num
#define PIN_NUM 13

using namespace daisy;
using namespace seed;

constexpr auto OUTPUT = GPIO::Mode::OUTPUT;
constexpr auto INPUT = GPIO::Mode::INPUT;

DaisySeed hw;
GPIO pin[PIN_NUM+1];

/*
find what the next pin is connected to and in what direction:
one pin first turns into an input, then loop through each pin
individually to find which one connnects.
redo the loop but instead reverse the charge flow
*/

int nextpin(int& i, int& j) {

  //arbitrary pin -> pin[i]
  pin[i].Init(hw.GetPin(i), INPUT, GPIO::Pull::PULLDOWN);
  System::Delay(1);
  for(int k = i-1; k>=0; k--) {
   pin[k].Init(hw.GetPin(k), OUTPUT);
   pin[k].Write(true);
   System::Delay(1);
   if(pin[i].Read()) {
     j = k;
     pin[k].Init(hw.GetPin(k), INPUT, GPIO::Pull::PULLDOWN);
     System::Delay(1);
     return 1;
   }
  pin[k].Init(hw.GetPin(k), INPUT, GPIO::Pull::PULLDOWN);
  }
  for(int k = i+1; k<=PIN_NUM; k++) {
   pin[k].Init(hw.GetPin(k), OUTPUT);
   pin[k].Write(true);
   System::Delay(1);
   if(pin[i].Read()) {
     pin[k].Init(hw.GetPin(k), INPUT, GPIO::Pull::PULLDOWN);
     j = k;
     return 1;
   }
   pin[k].Init(hw.GetPin(k), INPUT, GPIO::Pull::PULLDOWN);
  }

  //arbitrary pin <- pin[i]
  pin[i].Init(hw.GetPin(i), OUTPUT);
  pin[i].Write(true);
   System::Delay(1);
  for(int k = i-1; k>=0; k--) {
   pin[k].Init(hw.GetPin(k), INPUT, GPIO::Pull::PULLDOWN);
   System::Delay(1);
   if(pin[k].Read()) {
     pin[i].Init(hw.GetPin(i), INPUT, GPIO::Pull::PULLDOWN);
     j = k;
     return 2;
   }
  }
  
  for(int k = i+1; k<=PIN_NUM; k++) {
   pin[k].Init(hw.GetPin(k), INPUT, GPIO::Pull::PULLDOWN);
   System::Delay(1);
   if(pin[k].Read()) {
     j = k;
     pin[i].Init(hw.GetPin(i), INPUT, GPIO::Pull::PULLDOWN);
     return 2;
   }
  }
  pin[i].Init(hw.GetPin(i), INPUT, GPIO::Pull::PULLDOWN);
  return 0;
}

int main(void) {

    hw.Configure();
    hw.Init();
    hw.StartLog();

    int i = 0, j = 0;

    while(1) {
      for(i = 0; i <= PIN_NUM ; i++) {
   
          switch(nextpin(i,j)) {
              case 1:
                hw.PrintLine("D%d -> D%d", j,i);
                while(nextpin(i,j)) {};
                break;
              case 2:
                hw.PrintLine("D%d -> D%d", i,j);
                while(nextpin(i,j)) {};
                break;
              default:
                break;
          }

          System::Delay(5);
      }
    }
}
