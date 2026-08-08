#include<stdio.h>
#include<stdint.h>
uint8_t GPIO_REGISTER = 0;
void display_register(){
    printf("\n==========GPIO REGISTER==========\n");
    printf("Binary: "); 
    for(int bit = 7; bit>=0; bit--){
        printf("%d",(GPIO_REGISTER >> bit) & 1);
    }
    printf("\nHex    : 0x%02X", GPIO_REGISTER);
    printf("\nDecimal: %u", GPIO_REGISTER);
    printf("\n====================================\n");
}
void display_menu(){
    printf("\n1.set bit\n");
    printf("\n2. clear bit\n");
    printf("\n3. toggle bit\n");
    printf("\n4. read bit\n");
    printf("\n5. read bit field\n");
    printf("\n6. write bit field\n");
    printf("\n7. reset register\n");
    printf("\n8. exit\n");
    

}
void set_bit(){
    int bit;
    printf("\nEnter bit postion to set:\n");
    scanf("%d",&bit);
    if(bit < 0 || bit > 7){
        printf("Invalid bit position\n");
        return;
    }
    GPIO_REGISTER |= (1 << bit);
    printf("Bit is set successfully\n");
}
void clear_bit(){

    int bit;
    printf("\nEnter bit postion to clear:\n");
    scanf("%d",&bit);
    if(bit < 0 || bit > 7){
        printf("Invalid bit position\n");
        return;
    }
    GPIO_REGISTER &= ~(1 << bit);
    printf("Bit is cleared successfully.\n");
}
void toggle_bit(){
    int bit;
    printf("\nEnter bit postion to toggle:\n");
    scanf("%d",&bit);
    if(bit < 0 || bit > 7){
        printf("Invalid bit position\n");
        return;
    }
    GPIO_REGISTER ^= (1 << bit);
    printf("Bit is toggled.\n"); 
}
void read_bit(){
    int bit;
    printf("\nEnter position to read bit:\n");
    scanf("%d",&bit);
    if(bit < 0 || bit > 7){
        printf("Invalid bit position\n");
        return;
    }
   int value = (GPIO_REGISTER >> bit) & 1;
   printf("Bit %d = %d\n",bit,value);

}
void read_bit_field(){
    int start_bit;
    int width;
    printf("\nEnter position to start bit:\n");
    scanf("%d",&start_bit);
    if(start_bit < 0 || start_bit > 7){
        printf("Invalid bit position\n");
        return;
    }
    printf("Enter width of field:\n");
    scanf("%d",&width);
    if(width <= 0 || width+start_bit > 8){
        printf("Invalid field width\n");
        return;
    }
    int mask = ((1 << width)-1) << start_bit;
    int value = (GPIO_REGISTER & mask) >> start_bit;
    printf("Extracted field:%d\n",value);  
}
void write_bit_field(){
    int start_bit;
    int width;
    int new_value;
    printf("\nEnter position to start bit:\n");
    scanf("%d",&start_bit);
    if(start_bit < 0 || start_bit > 7){
        printf("Invalid bit position\n");
        return;
    }
    printf("Enter width of field:\n");
    scanf("%d",&width);
    if(width <= 0 || width+start_bit > 8){
        printf("Invalid field width\n");
        return;
    }
    printf("\nEnter new value:\n");
    scanf("%d",&new_value);
    if(new_value < 0 || new_value >= (1 << width))
{
    printf("Invalid value for given width.\n");
    return;
}
    int mask = ((1 << width)-1) << start_bit;
    GPIO_REGISTER &= ~mask;
    GPIO_REGISTER |= (new_value << start_bit);    
}
void reset_register(){
    GPIO_REGISTER = 0;
    printf("\nRegister is reset successfully\n");
}
void exit_register(){
    printf("\nExited from register\n");
}
int main()
{
    int choice;

    printf("========================================\n");
    printf("       GPIO REGISTER SIMULATOR\n");
    printf("========================================\n");

    do
    {
        display_register();
        display_menu();
        printf("Enter a choice: \n");
        scanf("%d",&choice);
        switch (choice)
        {
        case 1:
            set_bit();
            break;
        case 2: 
            clear_bit();
            break;
        case 3:
            toggle_bit();
            break;
        case 4:
            read_bit();
            break;
        case 5:
            read_bit_field();
            break;
        case 6:
            write_bit_field();
            break;
        case 7:
            reset_register();
            break;
        case 8:
            exit_register();
            break;
        default:
            printf("invalid choice.\n");
            break;
        }
    } 
    while (choice != 8);
    
    
    return 0;
}