/*
 タイトル　簡易タイマー Ver1.0
 作成日　　2025/11/02
 作成者　　hfghjjfrh
 
 備考　　・GP0,GP1は出力ピン,GP2,GP3は入力ピンに設定しています
 　　　　・
 */

#include <xc.h>


#pragma config WDTE = OFF
#pragma config CP   = OFF
#pragma config MCLRE = OFF

#define _XTAL_FREQ 4000000  // 内部OSC 4MHz
#define SEC_TIME 1790

void main(void)
{
    
    ADCON0 = 0x00;           // 全ピンデジタル
    TRISGPIO = 0b00001100;
    GPIO = 0x00;
    unsigned char flag = 0;
    unsigned int timeset = 0;
    unsigned int time = 0; 
    int i;
    while (1)
    {
        if(GP2==1 && !flag){
            __delay_ms(50);
            while(GP2==1);
            timeset++;
            if(timeset>2) timeset=0;
            
        }
        
        if(timeset==0 && !flag){
            time=60;
            GP0 = 1;
            __delay_ms(500);
            GP0 = 0;
            __delay_ms(500);
            
        }else if(timeset==1 && !flag){
            time=180;
            GP0 = 1;
            __delay_ms(200);
            GP0 = 0;
            __delay_ms(200);
        }
        else if(timeset==2 && !flag){
            time=300;
            GP0 = 1;
            __delay_ms(100);
            GP0 = 0;
            __delay_ms(100);
        }
        
        if(GP3==1){
            while(GP3==1);
            flag = 1;
            __delay_ms(50);
        }
        
        if(flag){
            if(time>0){
                time--;
                __delay_ms(SEC_TIME);
                if(time<=10){
                    GP0=1;
                }
            }
            else{
                for(i=0; i<5; i++){
                    GP1=1;
                    __delay_ms(1000);
                    GP1=0;
                    __delay_ms(1000);
                }
                flag=0;
                
            }
            if(GP3==1){
                while(GP3==1);
                flag=0;
                __delay_ms(50);
            }
        }
        else{
            GP0=0;
        }
    }
}
