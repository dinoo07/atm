#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>


#define MAX_USERS 100                    
#define FILENAME "bank_data.txt"         
#define ADMIN_USERNAME "admin"                
#define ADMIN_PASSWORD "2026"                 
#define USERNAME_LEN 20                  
#define PASSWORD_LEN 5                        
#define ACCOUNT_NUMBER_LEN 10                 


void load_data();
void save_data();
int initialize_admin();
void display_main_menu();
void attendant_login();
void user_login();
void attendant_menu();
void user_menu(int user_index);
void print_colored_message(int code, const char *message);
void open_account();
void update_account_prompt();
void show_all_users();
void search_account();
void block_unblock_account_prompt();
void attendant_update_menu(int user_index);
void admin_change_username(int user_index);
void admin_change_password(int user_index);
void admin_increase_balance(int user_index);
void block_unblock_user(int user_index);
void user_account_balance(int user_index);
void user_cash_transfer(int sender_index);
void user_cash_withdrawal(int user_index);
void user_change_password(int user_index);
int validate_4_digit_pin(const char *pin);



typedef struct {
    char username[USERNAME_LEN];            
    char password[PASSWORD_LEN];            
    char account_number[ACCOUNT_NUMBER_LEN + 1]; 
    double balance;                         
    int is_blocked;                         
} User;



User users[MAX_USERS];                      
int user_count = 0;                        



int main()
 {
    
    load_data();
    
    if (initialize_admin()) 
	{
        print_colored_message(94, "Initial admin configuration complete.");
    }

    int choice;
    while (1)
	 {
        display_main_menu();
       
        if (scanf("%d", &choice) != 1)
		 {
            print_colored_message(91, "Invalid input.");
            while (getchar() != '\n'); 
            continue;
        }
        
        while (getchar() != '\n'); 

        switch (choice) 
		{
            case 1:
                attendant_login();
                break;
            case 2:
                user_login();
                break;
            case 3:
                printf("Being recorded...\n");
                save_data(); 
                return 0;
            default:
                print_colored_message(91, "Invalid. Please try again.");
        }
    }
    
}


void print_colored_message(int code, const char *message) 
{
    printf("\033[%dm%s\033[0m\n", code, message);
}



void load_data()
 {
    FILE *file = fopen(FILENAME, "r");
    if (file == NULL)
	 {
        print_colored_message(93, "Data file 'bank_data.txt' not found.");
        user_count = 0;
        return;
    }

    user_count = 0;
    
    while (user_count < MAX_USERS && 
           fscanf(file, "%19s %4s %10s %lf %d\n", users[user_count].username, users[user_count].password, users[user_count].account_number, &users[user_count].balance, &users[user_count].is_blocked) == 5)
				   {
        user_count++;
    }
    fclose(file);
  
}


void save_data() 
{
    FILE *file = fopen(FILENAME, "w");
    if (file == NULL) {
        perror("Error!\n saving data");
        return;
    }
int i;
    for ( i = 0; i < user_count; i++)
	 {
        
        fprintf(file, "%s %s %s %.2f %d\n",  users[i].username, users[i].password, users[i].account_number, users[i].balance,users[i].is_blocked);
    }
    fclose(file);
    printf("Data successfully saved.\n");
}


int initialize_admin() 
{
	int i;
    for ( i = 0; i < user_count; i++) 
	{
        if (strcmp(users[i].username, ADMIN_USERNAME) == 0)
		 {
            return 0; 
        }
    }

    if (user_count < MAX_USERS) 
	{
        strcpy(users[user_count].username, ADMIN_USERNAME);
        strcpy(users[user_count].password, ADMIN_PASSWORD);
        strcpy(users[user_count].account_number, "1212121212");
        
        users[user_count].balance = 8000; 
        users[user_count].is_blocked = 0; 
        
        user_count++;
        
        printf("Admin account created.\n");
        save_data();
        return 1;
    }
    return 0;
}


void display_main_menu() 
{
    printf("\n*****************************************************\n");
    printf(" BANK ATM\n");
    printf("*****************************************************\n\n");
    printf("1- Login as attendant\n");
    printf("2- Login as user\n");
    printf("3- Exit \n");
    printf("\n*****************************************************\n");
}

void attendant_login()
 {
    char username[USERNAME_LEN];
    char password[PASSWORD_LEN];
    
    
	
    printf("ATTENDANT MENU: \n");
    printf("\n*****************************************************\n");
    printf("Username :", ADMIN_USERNAME);
    if (scanf("%19s", username) != 1) 
	return;
    
    printf("Password : ", ADMIN_PASSWORD);
    if (scanf("%4s", password) != 1) 
	return;

    if (strcmp(username, ADMIN_USERNAME) == 0 && strcmp(password, ADMIN_PASSWORD) == 0) 
	{
        print_colored_message(92, "Login Successful. Welcome.");
        attendant_menu();
    } 
	else
	 {
        print_colored_message(91, "ERROR\nIncorrect username or password.");
    }
}

void user_login() 
{
    char username[USERNAME_LEN];
    char password[PASSWORD_LEN];
    
    system("cls");
	Sleep(1000);
    
    printf("USER MENU\n");
    printf("\n*****************************************************\n\n");
    printf("Username: ");
    
    if (scanf("%19s", username) != 1)
	return;
	
    printf("Password: ");
    
    if (scanf("%4s", password) != 1) 
	return;

    for (int i = 0; i < user_count; i++) 
	{
        
        if (strcmp(users[i].username, ADMIN_USERNAME) != 0 && strcmp(users[i].username, username) == 0 && strcmp(users[i].password, password) == 0)
			 {
            
            if (users[i].is_blocked)
			 {
                print_colored_message(91, "Error\nYour account is blocked.");
                return;
            }
            
            print_colored_message(92, "Login Successful.");
            user_menu(i); 
            return;
        }
    }
    print_colored_message(91, "ERROR\nUser not found or incorrect password.");
}

void attendant_menu() {
    int choice;
    while (1) {
    	
    	
		
		
        printf("\n*****************************************************\n");
        printf("ATTENDANT MENU\n");
        printf("\n*****************************************************\n\n");
        printf("1- Open an account\n");
        printf("2- Update an account\n");
        printf("3- Show all users \n");
        printf("4- Search for an account\n");
        printf("5- Block/Unblock account\n");
        printf("6- Back to the main menu\n");
        
        
        if (scanf("%d", &choice) != 1)
		 {
            print_colored_message(91, "Invalid input. Please enter a number.");
            while (getchar() != '\n'); 
            continue;
        }
        while (getchar() != '\n'); 

        switch (choice) 
		{
            case 1:
			 open_account(); 
			 break;
			 
            case 2: 
			update_account_prompt(); 
			break;
			
            case 3: 
			show_all_users(); 
			break;
			
            case 4: 
			search_account(); 
			break;
			
            case 5: 
			block_unblock_account_prompt(); 
			break;
			
            case 6:
			 printf("Exiting.\n");
			return;
			 
            default:
			 print_colored_message(91, "Invalid choice.");
        }
    }
}


int is_all_digits(const char *str, int len)
 {
    if (strlen(str) != len) 
	return 0;
	
    for (int i = 0; i < len; i++) 
	{
        if (!isdigit((unsigned char)str[i])) 
		return 0;
		
    }
    return 1;
}

void open_account() 
{
    if (user_count >= MAX_USERS) 
	{
        print_colored_message(91, "Error\nMax user limit reached.");
        return;
    }

    char username[USERNAME_LEN];
    char password[PASSWORD_LEN];
    char account_number[ACCOUNT_NUMBER_LEN + 1];
    double balance;
    int i;

    printf(" New account opening \n");
    
    printf("1. New Username : ");
    if (scanf("%19s", username) != 1) 
	return;


    for (i = 0; i < user_count; i++)
	 {
        if (strcmp(users[i].username, username) == 0) 
		{
            print_colored_message(91, "Error\nThis username already exists.");
            return;
        }
        for (size_t j = 0; j < strlen(username); j++) 
		{
            if (!isalpha((unsigned char)username[j])) 
			{
                print_colored_message(91, "Error: Username must contain only English letters.");
                return;
            }
        }
    }

    printf(" Account number: ");
    if (scanf("%10s", account_number) != 1 || !is_all_digits(account_number, ACCOUNT_NUMBER_LEN))
	 {
        print_colored_message(91, "Error\nAccount number must be exactly 10 digits.");
        return;
    }
    
    for (i = 0; i < user_count; i++) 
	{
        if (strcmp(users[i].account_number, account_number) == 0) 
		{
            print_colored_message(91, "Error\nThis account number is already registered.");
            return;
        }
    }

    printf("Password : ");
    if (scanf("%4s", password) != 1 || !validate_4_digit_pin(password)) 
	{
         print_colored_message(91, "Error\nPassword must be exactly 4 digits.");
         return;
    }

    printf("Balance: ");
    if (scanf("%lf", &balance) != 1 || balance < 0)
	 {
        print_colored_message(91, "Error\nInvalid or negative amount.");
        while (getchar() != '\n');
        return;
    }

    strcpy(users[user_count].username, username);
    strcpy(users[user_count].password, password);
    strcpy(users[user_count].account_number, account_number);
    
    users[user_count].balance = balance;
    users[user_count].is_blocked = 0;
    
    user_count++;
    
    print_colored_message(92, "Success! Account opened for user '%s'.");
    save_data();
}

void update_account_prompt() 
{
    char auth_username[USERNAME_LEN];
    char auth_password[PASSWORD_LEN];
    int target_index = -1;

	system("cls");
	Sleep(1000);
	
    printf("Update an account:\n");
    printf("\n*****************************************************\n");
    printf("Username: ");
    if (scanf("%19s", auth_username) != 1) 
	return;
	
    printf("Password: ");
    if (scanf("%4s", auth_password) != 1)
	return;

    for (int i = 0; i < user_count; i++) 
	{
        if (strcmp(users[i].username, auth_username) == 0 && 
            strcmp(users[i].password, auth_password) == 0) 
			{
            target_index = i;
            break;
        }
    }

    if (target_index != -1)
	 {
        attendant_update_menu(target_index);
    } else {
        print_colored_message(91, "ERROR\n User not found or password is incorrect.");
    }
}

void attendant_update_menu(int user_index)
 {
    int choice;
    while (1) 
	{
        User *user = &users[user_index];
        
        
		
        printf(" Editing Account: %s\n", user->username);
         printf("\n*****************************************************\n");
        printf("Current Balance: $%.2f, status:%s  \n", user->balance, user->is_blocked ? "BLOCKED" : "Active");
        printf("1- Change Username\n");
        printf("2- Change Password\n");
        printf("3- Increase Balance\n");
        printf("4- Block/Unblock Account \n");
        printf("5- Back to the attendant menu\n");
       
        
        if (scanf("%d", &choice) != 1)
		 {
            print_colored_message(91, "Invalid.");
            while (getchar() != '\n'); 
            continue;
        }
        while (getchar() != '\n');

        switch (choice) 
		{
            case 1:
			 admin_change_username(user_index); 
			 break;
			 
            case 2:
			 admin_change_password(user_index); 
			 break;
			 
            case 3: 
			admin_increase_balance(user_index); 
			break;
			
            case 4: 
			block_unblock_user(user_index); 
			break;
			
            case 5: 
			printf("Returning to Attendant Menu.\n"); 
			return;
			
            default: print_colored_message(91, "Invalid choice.");
        }
        
        if (choice >= 1 && choice <= 4) 
		{
            save_data(); 
        }
    }
}

void admin_change_username(int user_index) 
{
    char new_username[USERNAME_LEN];
    
    printf("New Username:");
    if (scanf("%19s", new_username) != 1) 
	return;

    if (strlen(new_username) > 0 && !isalpha((unsigned char)new_username[0])) 
	{
        print_colored_message(91, "Error\nUsername must start with an English letter.");
        return;
    }
    
    for (int i = 0; i < user_count; i++)
	 {
        
        if (i != user_index && strcmp(users[i].username, new_username) == 0) 
		{
            print_colored_message(91, "Error\nUsername is a duplicate.");
            return;
        }
    }

    printf("Username successfully changed from '%s' to '%s'.\n", users[user_index].username, new_username);
    strcpy(users[user_index].username, new_username);
}

void admin_change_password(int user_index)
 {
    char new_password[PASSWORD_LEN];
    printf(" Password: ");
    if (scanf("%4s", new_password) != 1) 
	return;
    
    if (validate_4_digit_pin(new_password)) 
	{
        strcpy(users[user_index].password, new_password);
        print_colored_message(92, "Password updated successfully.");
    }
	 else
	 {
        print_colored_message(91, "Error: Password must be exactly 4 digits.");
    }
}

void admin_increase_balance(int user_index)
 {
    double amount;
    printf("Amount to increase balance by ($): ");
    if (scanf("%lf", &amount) != 1 || amount <= 0)
	 {
        print_colored_message(91, "Error\n Amount must be a positive number.");
        while (getchar() != '\n');
        return;
    }
    
    users[user_index].balance += amount;
    printf("Balance successfully increased. New balance: $%.2f\n", users[user_index].balance);
}

void show_all_users() 

{
	
	
    printf(" Show all users:\n");
    printf("\n*****************************************************\n");
    
    
    for (int i = 0; i < user_count - 1; i++)
	 {
        for (int j = i + 1; j < user_count; j++)
		 {
            if (strcmp(users[i].username, users[j].username) > 0)
			 {
                User temp = users[i];
                users[i] = users[j];
                users[j] = temp;
            }
        }
    }
    
    int found_user = 0;
    printf("----------------------------------------------------------------------------------\n");
    printf("| %-15s | %-12s | %-15s | %-10s |\n", "Username", "Account No", "Balance (USD)", "Status");
    printf("----------------------------------------------------------------------------------\n");
    
    for (int i = 0; i < user_count; i++)
	 {
        if (strcmp(users[i].username, ADMIN_USERNAME) != 0)
		 {
            printf("| %-15s | %-12s | %-15.2f | %-10s |\n", 
                   users[i].username, 
                   users[i].account_number, 
                   users[i].balance, 
                   users[i].is_blocked ? "BLOCKED" : "Active");
            found_user = 1;
        }
    }
    printf("----------------------------------------------------------------------------------\n");

    if (!found_user) 
	{
        printf("No regula user accounts registered.\n");
    }
    print_colored_message(93, "Admin details .");
}

void search_account()
 {
    char search_username[USERNAME_LEN];
    printf("username  ");
    if (scanf("%19s", search_username) != 1) 
	return;

    for (int i = 0; i < user_count; i++) 
	{
        if (strcmp(users[i].username, search_username) == 0)
		 {
            printf("\n\033[92mAccount details found for: %s\033[0m\n", users[i].username);
            printf("Account Number: %s\n", users[i].account_number);
            printf("Password : %s\n", users[i].password);
            printf("Current Balance: $%.2f\n", users[i].balance);
            printf("Status: %s\n", users[i].is_blocked ? "BLOCKED" : "Active");
            return;
        }
    }
    print_colored_message(91, "User not found with that username.");
}

void block_unblock_account_prompt() 
{
    char auth_username[USERNAME_LEN];
    char auth_password[PASSWORD_LEN];
    int target_index = -1;
    
	system("cls");
	Sleep(1000);
		
    printf("Account Status: \n");
     printf("\n*****************************************************\n");
    printf("Username: ");
    if (scanf("%19s", auth_username) != 1) 
	return;
    
    if (strcmp(auth_username, ADMIN_USERNAME) == 0) 
	{
        print_colored_message(91, "Managing the main admin account via this menu is prohibited.");
        return;
    }

    printf(" Password : ");
    if (scanf("%4s", auth_password) != 1) return;

    for (int i = 0; i < user_count; i++)
	 {
        if (strcmp(users[i].username, auth_username) == 0 && 
            strcmp(users[i].password, auth_password) == 0) 
			{
            target_index = i;
            break;
        }
    }
    
    if (target_index != -1) 
	{
        block_unblock_user(target_index);
    } else {
        print_colored_message(91, "Verification failed.");
    }
}

void block_unblock_user(int user_index) 

{
    char confirm;
    User *user = &users[user_index];

    if (user->is_blocked) 
	{
        printf("Account %s is currently BLOCKED. Do you wish to ACTIVATE it? (y/n): ", user->username);
        scanf(" %c", &confirm); 
        if (tolower(confirm) == 'y') 
		{
            user->is_blocked = 0;
            print_colored_message(92, "Account successfully activated.");
        }
    } 
	else
	 {
        printf("Account %s is currently Active. Do you wish to BLOCK it? (y/n): ", user->username);
        scanf(" %c", &confirm);
        if (tolower(confirm) == 'y')
		 {
            user->is_blocked = 1;
            print_colored_message(91, "Account successfully blocked.");
        }
    }
}



void user_menu(int user_index)
 {
    int choice;
    while (1) 
	{
		
        printf("\n***************************************\n");
        printf("USER MENU: %s \n", users[user_index].username);
        printf("\n***************************************\n");
        printf("1. View Account Balance\n");
        printf("2. Cash Transfer\n");
        printf("3. Cash Withdrawal\n");
        printf("4. Change Password\n");
        printf("5. Logout\n");
        
        
        if (scanf("%d", &choice) != 1)
		 {
            print_colored_message(91, "Invalid input.");
            while (getchar() != '\n'); 
            continue;
        }
        while (getchar() != '\n'); 

        switch (choice) 
		{
            case 1: 
			user_account_balance(user_index); 
			break;
			
            case 2: 
			user_cash_transfer(user_index); 
			break;
			
            case 3: 
			user_cash_withdrawal(user_index); 
			break;
			
            case 4: 
			user_change_password(user_index); 
			break;
			
            case 5: 
			printf("Logging out...\n"); 
			return;
			
            default:
			 print_colored_message(91, "Invalid selection.");
        }
    }
}


int validate_4_digit_pin(const char *pin) 
{
    if (strlen(pin) != 4) return 0;
    for (int i = 0; i < 4; i++) 
	{
        if (!isdigit((unsigned char)pin[i])) return 0;
    }
    return 1;
}

void user_account_balance(int user_index)
 {
 		system("cls");
		Sleep(1000);
    printf(" Account Balance:\n");
    printf("Your current balance is: \033[92m$%.2f USD\033[0m\n", users[user_index].balance);
}

void user_cash_transfer(int sender_index) 
{
    char recipient_username[USERNAME_LEN];
    double amount;
    int recipient_index = -1;
    
    	system("cls");
		Sleep(1000);
		
    printf("\nCash Transfer:\n");
     printf("\n*****************************************************\n");
    printf("Recipient Username: ");
    if (scanf("%19s", recipient_username) != 1) return;
    
    printf("Transfer Amount: ");
    if (scanf("%lf", &amount) != 1 || amount <= 0) 
	{
        print_colored_message(91, "Error: Transfer amount must be positive.");
        while (getchar() != '\n');
        return;
    }

    if (users[sender_index].balance < amount)
	 {
        print_colored_message(91, "Error: Insufficient funds.");
        return;
    }

    for (int i = 0; i < user_count; i++) 
	{
        if (strcmp(users[i].username, recipient_username) == 0)
		 {
            recipient_index = i;
            break;
        }
    }

    if (recipient_index != -1 && recipient_index != sender_index) 
	{
      
        users[sender_index].balance -= amount;
        users[recipient_index].balance += amount;
        
        print_colored_message(92, "Transfer completed successfully.");
        printf("Amount $%.2f sent to %s.\n", amount, recipient_username);
        printf("Your new balance: $%.2f\n", users[sender_index].balance);
        save_data();
    }
	 else if (recipient_index == sender_index) {
        print_colored_message(91, "Error: Cannot transfer funds to your own account.");
    } 
    else 
	{
        print_colored_message(91, "Error: Recipient user not found.");
    }
}

void user_cash_withdrawal(int user_index)
 {
    double withdrawal_amount;
    printf("Cash Withdrawal:\n");
     printf("\n*****************************************************\n");
    printf("Amount to withdraw ($): ");
    if (scanf("%lf", &withdrawal_amount) != 1 || withdrawal_amount <= 0) 
	{
        print_colored_message(91, "Error: Withdrawal amount must be positive.");
        while (getchar() != '\n');
        return;
    }

    if (users[user_index].balance >= withdrawal_amount) 
	{
        users[user_index].balance -= withdrawal_amount;
        printf("\033[92mWithdrawal successful! $%.2f dispensed.\033[0m\n", withdrawal_amount);
        printf("Your new balance: $%.2f\n", users[user_index].balance);
        save_data();
    } else 
	{
        print_colored_message(91, "Withdrawal failed. Insufficient balance.");
    }
}

void user_change_password(int user_index)
 {
    char old_password[PASSWORD_LEN];
    char new_password[PASSWORD_LEN];
    
    	system("cls");
		Sleep(1000);
    printf("Change Password\n");
    
    printf("Enter your current 4-digit PIN: ");
    if (scanf("%4s", old_password) != 1) 
	return;
    
    if (strcmp(old_password, users[user_index].password) != 0) 
	{
        print_colored_message(91, "Password change failed. Incorrect current PIN.");
        return;
    }
        
    printf("Enter new 4-digit PIN: ");
    if (scanf("%4s", new_password) != 1) 
	return;

    if (validate_4_digit_pin(new_password)) 
	{
        strcpy(users[user_index].password, new_password);
        print_colored_message(92, "PIN successfully updated for the user.");
        save_data();
    } 
	else 
	{
        print_colored_message(91, "Error: New PIN must be exactly 4 digits.");
    }
}


