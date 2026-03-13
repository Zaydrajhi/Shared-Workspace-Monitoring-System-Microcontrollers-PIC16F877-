void main() {
unsigned short i;
TRISB=0X00;
portb=EEPROM_Read(0)     ;delay_ms(21);
if ((portb==0)   &&  (portb.b1==0) &&   (portb.b2==0)  &&     (portb.b3==0) )   portb=0X01;
while (1){
portb=portb<<1 ;
delay_ms(1000);
EEPROM_Write (0,portb);
if (portb.b3==1) {portb=1;delay_ms(1000); }
}
}