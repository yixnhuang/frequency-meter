#include <REGX52.H>

//----------------------Seven-segment display lookup table----------------------
unsigned char NixieTable[] = {0x3F,0x06,0x5B,0x4F,
                              0x66,0x6D,0x7D,0x07,
                              0x7F,0x6F};  // 0~9

unsigned long fre = 0;      // Store the measured frequency
unsigned char time = 0;     // Timer 2 timing flag
unsigned int count = 0;     // Timer 0 overflow counter

//----------------------Delay function----------------------
void Delay(unsigned int xms)
{
    unsigned char i, j;
    while(xms--)
    {
        i = 2;
        j = 239;
        do
        {
            while (--j);
        } while (--i);
    }
}

//----------------------Seven-segment display----------------------
void Nixie(unsigned char Location, unsigned char Number)
{
    // Digit-select output (common cathode)
    switch(Location)
    {
        case 1: P1_4=0; P1_5=1; P1_6=1; P1_7=1; break;
        case 2: P1_4=1; P1_5=0; P1_6=1; P1_7=1; break;
        case 3: P1_4=1; P1_5=1; P1_6=0; P1_7=1; break;
        case 4: P1_4=1; P1_5=1; P1_6=1; P1_7=0; break;
    }
    P0 = NixieTable[Number];  // Segment-code output
    Delay(1);                  // Hold the display briefly
    P0 = 0x00;                 // Clear the output to prevent ghosting
}

//----------------------Timer initialization----------------------
void timer_init(void)
{
    // Use Timer 0 as the external counter
    TMOD &= 0xF0; // Clear the lower four bits
    TMOD |= 0x05; // Timer 0, mode 1 (16-bit counter)
    TH0 = 0;
    TL0 = 0;
    TR0 = 1;      // Start Timer 0
    ET0 = 1;      // Enable the Timer 0 interrupt

    // Use Timer 2 for the one-second interval
    RCAP2H = (65536-62500)/256; // 12 MHz crystal, 62.5 ms per interval
    RCAP2L = (65536-62500)%256;
    TH2 = RCAP2H;
    TL2 = RCAP2L;
    TR2 = 1;
    ET2 = 1;

    EA = 1; // Enable global interrupts
}

//----------------------Timer 2 interrupt, every 62.5 ms----------------------
void timer2(void) interrupt 5
{
    TF2 = 0;
    time++;
    if(time == 16) // 16*62.5ms ≈ 1s
    {
        time = 0;

        TR0 = 0; // Stop counting
        fre = (unsigned long)count * 65536 + ((TH0 << 8) | TL0); // Read the measured frequency
        count = 0;
        TH0 = 0; TL0 = 0; // Clear the counter
        TR0 = 1; // Restart the counter
    }
}

//----------------------Timer 0 interrupt (overflow)----------------------
void timer0(void) interrupt 1
{
    count++; // Increment the overflow count
}

//----------------------Main function----------------------
void main()
{
    timer_init(); // Initialize the timers

    while(1)
    {
        // Display the frequency on four digits (thousands, hundreds, tens, and ones)
        Nixie(1, fre / 1000 % 10); // Thousands digit
        Nixie(2, fre / 100 % 10);  // Hundreds digit
        Nixie(3, fre / 10 % 10);   // Tens digit
        Nixie(4, fre % 10);        // Ones digit
    }
}