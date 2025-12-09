// pic code for signal acquisition project 
// for adc reading and uart

#include <xc.h>
#include <stdio.h>
#include <stdint.h>  // for uint8_t / uint16_t 

#pragma config FOSC = INTOSC   
#pragma config WDTE = OFF    
#pragma config PWRTE = OFF    
#pragma config MCLRE = OFF    
#pragma config CP = OFF       
#pragma config CPD = OFF       
#pragma config BOREN = ON   
#pragma config CLKOUTEN = OFF 
#pragma config IESO = OFF      
#pragma config FCMEN = OFF    

#pragma config WRT = OFF      
#pragma config PLLEN = OFF     
#pragma config STVREN = ON     
#pragma config BORV = LO       
#pragma config LVP = OFF      


#define _XTAL_FREQ 8000000  
#define BAUD_RATE 115200    

// ADC sample speed
#define SAMPLE_PERIOD_US 125  



void osc_init();      
void uart_init();     
void adc_init();      
uint16_t adc_read();  

void uart_write_byte(uint8_t b);
void uart_write_uint16(uint16_t v);



//void blink_status_led(void) {
    // led for signal confirmation probably
    // TRISBbits.TRISB0 = 0;   // make LED pin output
    // LATBbits.LATB0 = !LATBbits.LATB0; 
// }





void osc_init() 
{
   
    OSCCONbits.IRCF = 0b1110; // 8MHz 
    OSCCONbits.SCS = 0b10;    // use internal oscillator
    
    __delay_ms(2);  
}


void uart_init()
{

    // configure pins for TX (output) and RX (input)
    TRISBbits.TRISB7 = 0;  // TX pin B7 is output
    TRISBbits.TRISB5 = 1;  // RX pin B5 in input

     // PIC16F1829 pin select for the UART
    TXCKSEL = 0;  //  RB7 for TX
    RXDTSEL = 0;  // RB5 for RX

   
    uint16_t brgVal = (_XTAL_FREQ / (4UL * BAUD_RATE)) - 1; //method for accurate baud rate

    BAUDCONbits.BRG16 = 1; //  16-bit baud generator on
    TXSTAbits.BRGH = 1;    // baud mode on highspeed

    SPBRGL = brgVal;       // low byte
    SPBRGH = brgVal >> 8;  // high byte >>8

    // set UART mode to async
    TXSTAbits.SYNC = 0;  
    RCSTAbits.SPEN = 1;   // enable serial port

    TXSTAbits.TXEN = 1;   //  transmit on
    RCSTAbits.CREN = 1;   //  continuous receive on
}


void adc_init() 
{

    //analog mode on RA0/
    ANSELAbits.ANSA0 = 1;  // RA0 = analog
    TRISAbits.TRISA0 = 1;  // RA0 input

    // ADC formatting + clock
    ADCON1bits.ADFM = 1;       
    ADCON1bits.ADCS = 0b110;
    ADCON1bits.ADPREF = 0;     

    ADCON0bits.CHS = 0;        
    ADCON0bits.ADON = 1;       

    __delay_us(100); 
}


uint16_t adc_read() 
{

    ADCON0bits.nfinisg = 1; // start conversion

    while (ADCON0bits.nfinisg)
      {
        // wait for ADC to finish
        // maybe add timeout? not today lol
    }

    // combine high + low ADC registers into one 16-bit value
    uint16_t result = ((uint16_t)ADRESH << 8) | ADRESL;

    return result; 
}



void uart_write_byte(uint8_t d)
{

  //  while (!PIR1bits.TXIF) 
//    {
        // wait until transmit buffer is empty
//    }

  //  TXREG = d;  
}


// send 16-bit value as two bytes
void uart_write_uint16(uint16_t v)
{

    uint8_t upper = v >> 8;   // top 8 bits
    uint8_t lower = v & 0xFF; // bottom 8 bits

    uart_write_byte(upper);
    uart_write_byte(lower);
}





void main(void)
{
    osc_init();  
    uart_init(); 
    adc_init();

    __delay_ms(150); // startup delay of 150

    while (1)
{

        uint16_t samp = adc_read(); 

        uart_write_uint16(samp);   

        __delay_us(SAMPLE_PERIOD_US); 
   // if (samp == 0xFFFF)
       // {
          
       // } 

}
}

        
       
