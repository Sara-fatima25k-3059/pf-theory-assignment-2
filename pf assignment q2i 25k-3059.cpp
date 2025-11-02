#include<stdio.h>
#include<string.h>  

void customerinformation(char name[100][50], int cnic[100], int customerCount);
void display(int productcode[100], int quantity[100], int price[100]);
void update(int productcode[100], int quantity[100], int soldcode, int soldqty);
void cart(int productcode[100], int quantity[100], int price[100], int cartcode[100], int cartqty[100], int *cartcount);
float totalbill(int cartcode[100], int cartqty[100], int productcode[100], int price[100], int cartcount);  
float applypromocode(float bill);
void invoice(char name[100][50], int cnic[100], float bill, float discountedbill, int customerCount); 

int main()
{
	char name[100][50];       
    int cnic[100];      
    int productcode[100]={100,101,102,103,104};
    int quantity[100]={2,3,4,5,6};
    int price[100]={200,300,400,500,600};
    int soldcode, soldqty;
    int cartcode[100], cartqty[100], cartcount = 0;
    float bill=0, discountedbill=0; 
	int choice, customerCount=0;  
	printf("-------SUPER MARKET--------");

	do{
	    printf("\n1)customer information\n2)display inventory\n3)update inventory\n4)Add to cart\n5)total bill\n6)promocode\n7)final invoice\n0)exit store\n");
	    printf("enter choice : ");
	    scanf("%d",&choice);
	
	    switch(choice)
	    {
		    case 1:
			    printf("\n-----customer information-----\n");
			    customerinformation(name, cnic, customerCount);
			    customerCount++;   
			    break;
			
		    case 2:
			    printf("\n-------inventory-------\n");
			    display(productcode, quantity, price);
			    break;
			
		    case 3:
			    printf("\n------Update inventory-------\n");
			    update(productcode, quantity, soldcode, soldqty);
			    break;
			
		    case 4:
			    printf("\n--------Cart-------\n");
			    cart(productcode, quantity, price, cartcode, cartqty, &cartcount);
			    break;
			
		    case 5:
			    printf("\n-------total bill-------\n");
			    bill = totalbill(cartcode, cartqty, productcode, price, cartcount); 
			    break;
			
		    case 6:
			    printf("\n------promo code------\n");
			    discountedbill = applypromocode(bill);
			    break;
			
		    case 7:
			    printf("\n-----Invoice------\n");
			    invoice(name, cnic, bill, discountedbill, customerCount); 
			    break;
			
		    case 0:
			    printf("\n-------exit------\n");
			    break;
			
		    default:
			    printf("\ninvalid input\n");
	    }

	}while(choice!=0);
}

void customerinformation(char name[100][50], int cnic[100], int customerCount)
{
     printf("Enter your name : ");
     getchar(); 
     scanf("%[^\n]", name[customerCount]);
     printf("Enter your cnic : ");
     scanf("%d", &cnic[customerCount]);
}

void display(int productcode[100], int quantity[100], int price[100])
{
	printf("Product Code\t Quantity \t Price\n");
	for(int i=0;i<5;i++)
	{
		printf("%d\t\t%d\t\t%d\n",productcode[i],quantity[i],price[i]);
	}
}

void update(int productcode[100], int quantity[100], int soldcode, int soldqty)
{
	int found=0;
	printf("Enter product code you want to purchase :");
	scanf("%d",&soldcode);
	printf("Enter quantity :");
	scanf("%d",&soldqty);
	for (int i=0;i<5;i++)
	{
		if (productcode[i]==soldcode)
		{
			found=1;
			if(soldqty<=quantity[i])
			{
				quantity[i]-=soldqty;
				printf("\nupdated inventory successfully\n");
				break;
		    }
		    else 
		    {
		    	printf("not enough stock\n");
		    	break;
			}
		}
	}
	if (found==0)
	{
		printf("invalid product code\n");
	}	
}

void cart(int productcode[100], int quantity[100], int price[100], int cartcode[100], int cartqty[100], int *cartcount)
{
    *cartcount=0;
    int a;
	do{	
	    update(productcode, quantity, cartcode[*cartcount], cartqty[*cartcount]);
	    (*cartcount)++;
	    printf("do u want to add items to your cart?(1)yes\t(0)no) : ");
	    scanf("%d",&a);
	}while(a!=0);
}

float totalbill(int cartcode[100], int cartqty[100], int productcode[100], int price[100], int cartcount)
{
	float bill=0;
	for (int i=0;i<=cartcount;i++)
	{
		for(int j=0;j<5;j++)
		{
			if(cartcode[i]==productcode[j])
			{
				bill += cartqty[i]*price[j];
			}
		}
	}
	return bill;  
}

float applypromocode(float bill)
{
    char code[20];    
    char promo[] = "EID2025";   
    float discount = 0;
    int same = 1;

    printf("\nEnter discount code if have any: ");
    scanf("%s", code);

    int i = 0;
    while(code[i] != '\0' || promo[i] != '\0')
    {
        if(code[i] != promo[i])
        {
            same = 0;
            break;
        }
        i++;
    }

    if(same == 1)
    {
        printf("--25%% discount applied--\n");
        discount = 0.25;
        bill = bill - (bill * discount);
        printf("Discounted bill is : %.2f\n", bill);
        return bill;
    }
    else
    {
        printf("Invalid promo code.\n");
        return bill;
    }
}


void invoice(char name[100][50], int cnic[100], float bill, float discountedbill, int customerCount)
{
	printf("Name : %s\n", name[customerCount-1]);
	printf("Cnic : %d\n", cnic[customerCount-1]);
	printf("Bill : %.2f\n", bill);
	printf("Discounted bill : %.2f\n", discountedbill);
}

