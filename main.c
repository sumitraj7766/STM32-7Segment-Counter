#include <stdint.h>
#include <stm32c031xx.h>
#include "systick.h"

//utilizando a sugestão mostrada na questão da montagem do display de 7 segmentos

//lado esquerdo de cima para baixo
#define resE (1U<<6) //PA6 12|13
#define resD (1U<<5) //PA5 10|11
#define resC (1U<<7) //PA7 14|15

//ponto decimal está abaixo do resC 

//lado direito de cima para baixo
#define resG (1U<<15) //PA15 30|31
#define resF (1U<<9) //PA9 18|19
#define resA (1U<<0) //PB0 0|1 unico b
#define resB (1U<<7) //PC7 14|15 

//botões necessarios para resolução da questão
#define btt1 (1U<<4) //PB4 crescente (branco)
#define btt2 (1U<<5) //PB5 decrescente (vermelho)
#define btt3 (1U<<10)//P10 set para 9 (amarelo)
#define btt4 (1U<<3) //PB3 reset 0 (azul)


#define GPIOAenable (1U<<0)
#define GPIOBenable (1U<<1)
#define GPIOCenable (1U<<2)


int main(){
  RCC-> IOPENR |= GPIOAenable| GPIOBenable | GPIOCenable; //habilita o clock
  
  //botões
  GPIOB->MODER &= ~(1U<<8); //BOTÃO INPUT PB4
  GPIOB->MODER &= ~(1U<<9);
  GPIOB->MODER &= ~(1U<<10); //BOTÃO INPUT PB5
  GPIOB->MODER &= ~(1U<<11);
  GPIOB->MODER &= ~(1U<<20); //BOTÃO INPUT PB10
  GPIOB->MODER &= ~(1U<<21);
  GPIOB->MODER &= ~(1U<<6); //BOTÃO INPUT PB3
  GPIOB->MODER &= ~(1U<<7);

  GPIOC->MODER |=  (1U<<14); //PC7
  GPIOC->MODER &= ~(1U<<15); 

  GPIOB->MODER |= (1U<<0); //PB0
  GPIOB->MODER &= ~(1U<<1);

  GPIOA->MODER |= (1U<<12); //PA6
  GPIOA->MODER &= ~(1U<<13);
  GPIOA->MODER |= (1U<<10); //PA5
  GPIOA->MODER &= ~(1U<<11);
  GPIOA->MODER |= (1U<<14); //PA7
  GPIOA->MODER &= ~(1U<<15);
  GPIOA->MODER |= (1U<<30); //PA15
  GPIOA->MODER &= ~(1U<<31);
  GPIOA->MODER |= (1U<<18); //PA9
  GPIOA->MODER &= ~(1U<<19);

int cnt = 0; //contador 
GPIOA->ODR |= resG; //para iniciar a linha G apagada 
  while(1){

if(GPIOB->IDR & btt1) //para o botão crescente 
        {
        cnt++;
        delayMs(220);
        if(cnt>9) cnt=0;
        }

        if(GPIOB->IDR & btt2) //para o botão decrescente
        {
          cnt--;
          if(cnt<0) cnt=9;
          delayMs(220);
        }
        if(GPIOB->IDR & btt3) //para o botão de set 9
        {
          cnt = 9;
          delayMs(220);
        }
        if(GPIOB->IDR & btt4) //para o botão reset 0
        {
          cnt = 0;
          delayMs(220);
        }
    
      if(cnt==0){
      //numero 0
      GPIOA->ODR &= ~resF;
      GPIOA->ODR &= ~resD;
      GPIOA->ODR &= ~resE;
      GPIOA->ODR &= ~resC;
      GPIOB->ODR &= ~resA;
      GPIOC->ODR &= ~resB;

      GPIOA->ODR |= resG;
   
      }
    
      if(cnt==1)
      {
        //numero 1
        GPIOA->ODR &= ~resC;
        GPIOC->ODR &= ~resB;

        GPIOB->ODR |= resA;
        GPIOA->ODR |= resF;
        GPIOA->ODR |= resD;
        GPIOA->ODR |=resE;
        GPIOA->ODR |=resG;
     
      }
    
      if(cnt==2)
      {
        //numero 2
        GPIOB->ODR &= ~resA;
        GPIOC->ODR &= ~resB;
        GPIOA->ODR &= ~resG;
        GPIOA->ODR &= ~resE;
        GPIOA->ODR &= ~resD;

        GPIOA->ODR |= resF;
        GPIOA->ODR |= resC;
       
      }
      
      if(cnt==3)
      {
        //numero 3
        GPIOB->ODR &= ~resA;
        GPIOC->ODR &= ~resB;
        GPIOA->ODR &= ~resG;
        GPIOA->ODR &= ~resC;
        GPIOA->ODR &= ~resD;

        GPIOA->ODR |= resE;
        GPIOA->ODR |= resF;
      
      }
  
      if(cnt==4)
      {
        //numero 4
        GPIOA->ODR &= ~resF;
        GPIOA->ODR &= ~resG;
        GPIOC->ODR &= ~resB;
        GPIOA->ODR &= ~resC;

        GPIOB->ODR |= resA;
        GPIOA->ODR |= resD;
        GPIOA->ODR |= resE;
     
      }
      
      if(cnt==5)
      {
        //numero 5
        GPIOB->ODR &= ~resA;
        GPIOA->ODR &= ~resF;
        GPIOA->ODR &= ~resG;
        GPIOA->ODR &= ~resC;
        GPIOA->ODR &= ~resD;

        GPIOC->ODR |= resB;
        GPIOA->ODR |= resE;
    
      }
    
      if(cnt==6)
      {
        //numero 6
        GPIOB->ODR &= ~resA;
        GPIOA->ODR &= ~resF;
        GPIOA->ODR &= ~resG;
        GPIOA->ODR &= ~resD;
        GPIOA->ODR &= ~resE;
        GPIOA->ODR &= ~resC;

        GPIOC->ODR |= resB;
    
      }
      
      if(cnt==7)
      {
        //numero 7
         GPIOB->ODR &= ~resA;
         GPIOC->ODR &= ~resB;
         GPIOA->ODR &= ~resC;

         GPIOA->ODR |= resD;
         GPIOA->ODR |= resE;
         GPIOA->ODR |= resF;
         GPIOA->ODR |= resG;
      
      }
    
      if(cnt==8)
      {
        //numero 8
        GPIOB->ODR &= ~resA;
        GPIOC->ODR &= ~resB;
        GPIOA->ODR &= ~resC;
        GPIOA->ODR &= ~resD;
        GPIOA->ODR &= ~resE;
        GPIOA->ODR &= ~resF;
        GPIOA->ODR &= ~resG;
      }
      
      if(cnt==9)
      {
        //numero 9
        GPIOB->ODR &= ~resA;
        GPIOC->ODR &= ~resB;
        GPIOA->ODR &= ~resC;
        GPIOA->ODR &= ~resD;
        
        GPIOA->ODR |= resE;

        GPIOA->ODR &= ~resF;
        GPIOA->ODR &= ~resG;
}
}
}
      
    

 
     

