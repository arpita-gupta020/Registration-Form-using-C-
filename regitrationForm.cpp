#include<iostream>
#include<string>
#include<fstream>
using namespace std;

class temp{
    string username,email,password;
    string searchusername,searchemail,searchpassword;
    fstream file;

    public:
    void login();
    void signup();
    void forgot();
}obj;


int main(){
    int choice;
    cout<<"Choose any one option :: "<<endl;
    cout<<1<<". Login"<<endl;
    cout<<2<<". Sign up"<<endl;
    cout<<3<<". Forgot Password"<<endl;
    cout<<4<<". Exit"<<endl;
    cout<<'\n';
    cin>>choice;
    cin.ignore();
    cout<<'\n';
    
    switch(choice){
        case 1:
        obj.login();
        break;
        case 2:
        obj.signup();
        break;
        case 3:
        obj.forgot();
        break;
        case 4:
        return 0;
        break;
        default:
        cout<<"Invalid option..."<<endl;
        break;
    }

    return 0;
}

void temp :: signup(){
    cout<<"Create Your Account"<<endl;
    cout<<"\nEnter username"<<endl;
    getline(cin,username);

    // *************this is the code to check the validity of the username************
    file.open("login_data.txt",ios :: in);
    string nameexist;
    int count=0;
    while(!file.eof()){
        getline(file,nameexist,'*');
        file.ignore(1000, '\n');
        if(username==nameexist){
            count=count+1;
        }
    }
    file.close();
    if(count!=0){
        cout<<"Invalid username.Username : "<<username<<" already exist"<<endl;
        cout<<"Try another username\n"<<endl;
        obj.signup();
        return;
    }
    // ************************

    cout<<"\nEnter email"<<endl;
    getline(cin,email);

    // *************this is the code to check the validity of the email************
    file.open("login_data.txt",ios :: in);
    string emailexist;
    count=0;
    while(!file.eof()){
        file.ignore(1000, '*');
        getline(file,emailexist,'*');
        file.ignore(1000, '\n');
        if(email==emailexist){
            count=count+1;
        }
    }
    file.close();
    if(count!=0){
        cout<<"Invalid email.Email : "<<email<<" already exist"<<endl;
        cout<<"Try another email\n"<<endl;
        obj.signup();
        return;
    }
    // ************************

    cout<<"\nEnter password"<<endl;
    getline(cin,password);

    file.open("login_data.txt",ios :: out | ios :: app);
    file<<username<<"*"<<email<<"*"<<password<<endl;
    file.close();

}

void temp :: login(){
    cout<<"Enter your login details"<<endl;
    cout<<"Enter your username :: ";
    getline(cin,searchusername);
    cout<<"\nEnter your password :: ";
    getline(cin,searchpassword);

    file.open("login_data.txt",ios :: in);
    int flag=0;
    while(!file.eof()){
        getline(file,username,'*');
        getline(file,email,'*');
        getline(file,password);

        if(username==searchusername){
            flag=1;
            if(password==searchpassword){
                cout<<"Account has been logined successfully"<<endl;
                break;
            }
            else{
                cout<<"Wrong Password"<<endl;
                cout<<"Choose one option..."<<endl;
                char var;
                cout<<"1-Try Again"<<endl;
                cout<<"2-Forgot Password?"<<endl;
                cout<<"3-There are chances that u have not signed up yet. First Sign up"<<endl;
                cin>>var;
                int flag2=0;
                while(var=='1'){
                    string pass;
                    cout<<"Enter your password again : ";
                    cin.ignore();
                    getline(cin,pass);
                    if(password==pass){
                        cout<<"Account has been logined successfully"<<endl;
                        flag2=1;
                        break;
                    }
                    else{
                        cout<<"Wrong Password"<<endl;
                        cout<<"Choose one option..."<<endl;
                        cout<<"1-Try Again"<<endl;
                        cout<<"2-Forgot Password?"<<endl;
                        cout<<"3-There are chances that u have not signed up yet. First Sign up"<<endl;
                        cin>>var; 
                    }
                }
                if(flag2==1){
                    break;
                }

                switch(var){
                    case '2':
                    file.close();
                    obj.forgot();
                    return;
                    case '3':
                    file.close();
                    obj.signup();
                    return;
                    default:
                    cout<<"Invalid option..."<<endl;
                    file.close();
                    return;
                }
            }
        }
    }
    if(flag==0){
        cout<<searchusername<<" username is not signed up yet first sign up the account then try to login"<<endl;
    }
    file.close();
}

void temp :: forgot(){
    cout<<"Enter your details"<<endl;
    cout<<"Enter your username :: ";
    getline(cin,searchusername);
    cout<<"\nEnter your email :: ";
    getline(cin,searchemail);

    file.open("login_data.txt",ios :: in);
    int flag=0;

    while(!file.eof()){
        getline(file,username,'*');
        getline(file,email,'*');
        getline(file,password,'\n');

        if(username==searchusername){
            flag=1;
            if(email==searchemail){
                cout<<"Your Password is : "<<password<<endl;
                file.close();
                break;
            }else{
                char var2;
                cout<<"Incorrect email"<<endl;
                cout<<"Choose one option..."<<endl;
                cout<<"1-Maybe entered email is incorrect or username for the coressponding email is not yours try to enter them again"<<endl;
                cout<<"2-There are chances that u have not signed up yet. First Sign up"<<endl;
                cin>>var2;
                // int flag3=0;
                // while(var2==1){
                //     string em;
                //     cout<<"Enter your email again : ";
                //     getline(cin,em);
                //     if(email==em){
                //         cout<<"Your Password is : "<<password<<endl;
                //         file.close();
                //         flag3=1;
                //         break;
                //     }else(
                //         cout<<"Incorrect email"<<endl;
                //         cout<<"Choose one option..."<<endl;
                //         cout<<"1-Maybe entered email is incorrect or username for the coressponding email is not yours try to enter again"<<endl;
                //         cout<<"2-There are chances that u have not signed up yet. First Sign up"<<endl;
                //         cin>>var2;
                //     )
                // }
                // if(flag3=1){
                //     break;
                // }
                switch(var2){
                    case '1':
                    file.close();
                    obj.forgot();
                    return;
                    case '2':
                    file.close();
                    obj.signup();
                    return;
                    default:
                    cout<<"Invalid option..."<<endl;
                    return;
                }
            }
        }
    }
    if(flag==0){
        cout<<"This username is not signed up yet first sign up the account then try to login"<<endl;
    }
    file.close();
}