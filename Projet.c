#define B_P PORTB.RB4
#define L_P PORTD.RD5
#define L_C PORTD.RD4
#define B_D PORTB.RB5

        int test3=0;
        int  nb_a;
        unsigned int nb = 0;
        int test2=0;
        int test=0;
        int nb_P;
void interrupt(){
     if(INTCON.RBIF){
        if(B_P == 1){
          if(nb_P<8){
          L_P = 1;
          delay_ms(3000);
          L_P = 0;
          test=1;
          nb_P ++;
          }
        }
         else if(B_D == 1) {
              nb_P --;
              test2=1;
         }
         if(nb_P == 8)
              L_C = 1;
         else
             L_C = 0;
             
         if(PORTB.RB6 == 0){
            PORTD.RD6=1;
            PORTD.RD7=1;
         }
         else{
            PORTD.RD6=0;
            PORTD.RD7=0;
         }
         INTCON.RBIF=0;
      }
      if(INTCON.INTF){
        test3=1;
         PORTC.RC6=0;
         while(PORTB.RB0==0){
            PORTD=10;
            delay_ms(500);
            PORTD=0;
            delay_ms(500);
         }
         INTCON.INTF=0;
      }
      if (INTCON.T0IF) {

            INTCON.T0IF = 0;
            nb++;

            
           if (nb >= 91) {

               PORTC.RC7 = 0;
               delay_ms(1000);
               nb = 0;
               TMR0=0;
             }
    }

  }


sbit LCD_RS at RC0_bit;
sbit LCD_EN at RC1_bit;
sbit LCD_D4 at RC2_bit;
sbit LCD_D5 at RC3_bit;
sbit LCD_D6 at RC4_bit;
sbit LCD_D7 at RC5_bit;

sbit LCD_RS_Direction at TRISC0_bit;
sbit LCD_EN_Direction at TRISC1_bit;
sbit LCD_D4_Direction at TRISC2_bit;
sbit LCD_D5_Direction at TRISC3_bit;
sbit LCD_D6_Direction at TRISC4_bit;
sbit LCD_D7_Direction at TRISC5_bit;


void main() {

  //----configuration------
    unsigned short T_min=0x18;
    unsigned short  T_max=0x25;
    unsigned short nb_alerte=0x00;

    int myInt,Tmin,Tmax;
    char txt[10];
    float T;
    ADCON1 = 0x80;
    TRISA = 0xFF;
    INTCON.GIE=1;
    INTCON.RBIE=1;
    INTCON.INTE=1;
    OPTION_REG.INTEDG =0;
     TMR0=0;
    TRISC=0;
    TRISB=0XFF;
    TRISD=0;

    //-------------intialisation-------------------///
     eeprom_write(1,T_max);
     eeprom_write(0,T_min);
     //nb_alerte=0;
    eeprom_write(2,nb_alerte);
     Tmin=eeprom_read(0);   delay_ms(27);
   Tmax=eeprom_read(1); delay_ms(27);
   PORTC=0b01000000;
    Lcd_Init();
    PORTE.RE0=0;
    PORTD=0;
    Lcd_Cmd(_LCD_CLEAR);
    Lcd_Cmd(_LCD_CURSOR_OFF);
    Lcd_Out(1, 1, "Bienvenue!");
    delay_ms(1000);
    Lcd_Cmd(_LCD_CLEAR);
      if(PORTB.RB6 == 0){
            PORTD.RD6=1;
            PORTD.RD7=1;
         }
         else{
            PORTD.RD6=0;
            PORTD.RD7=0;
         }



    while (1) {
       PORTC.RB6=1;
       
    //---------Capteur de temperature----------
    
    ADC_Init();
    T = ADC_Read(0);
    T = (T * 500 / 1023)+0.1;
    myInt = (int)T;
    IntToStr(myInt, txt);
      Lcd_Out(1, 1,"Temp=");
    Lcd_Out(1, 6, txt);
    Lcd_chr(1, 12, 0b11011111);
    Lcd_Out(1, 13,"C");
    
    //---------Gestion de la ventilation---------
    
   if(myInt >= Tmax){
       PORTC.RC7=1;
       INTCON.T0IE = 1;
       OPTION_REG.T0CS=0;
       OPTION_REG.PSA=0; OPTION_REG.PS2=1; OPTION_REG.PS1=1; OPTION_REG.PS0=0;



     }
     else if(myInt <= Tmin) {
         PORTC.RC7=0;

           }

         
   //-------------Gestion de la presence  ----------------------
   
        if(test==1){
             Lcd_Cmd(_LCD_CLEAR);
             Lcd_Out(1,1,"Presence detectee!");
             delay_ms(2000);
             Lcd_Cmd(_LCD_CLEAR);
             test=0;

          }
          if(test2==1){
             Lcd_Cmd(_LCD_CLEAR);
             Lcd_Out(1,1,"Quitter la salle!");
             delay_ms(2000);
             Lcd_Cmd(_LCD_CLEAR);
             test2=0;
          }
           if(test3==1) {
               nb_alerte++;
               eeprom_write(2,nb_alerte);
               nb_alerte=EEPROM_read(2);
               test3=0;
           }
    //-------------------------------------------------------------
    
    

        





    }
}