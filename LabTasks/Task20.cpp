//DIP: igh-Level Klassen sollen nicht von Low-Level Klassen abhängig sein, sondern beide von Interfaces.
// Interface: Abstrakte Klasse bzw Schnittstelle die Methods =0 definiert
#include <iostream>
#include <string>
using namespace std;

class AuthenticationResult{

    private:
        const bool _c_is_authenticated;
        const string _c_username;

    public:
        AuthenticationResult(bool is_authenticated, string username = "unauthenticated_user");
        string getUsername() const;
        bool isAuthenticated() const;
    
};

AuthenticationResult::AuthenticationResult(bool is_authenticated, string username):
    _c_is_authenticated(is_authenticated), _c_username(username){};

string AuthenticationResult::getUsername() const{
        return _c_username;
    };

bool AuthenticationResult::isAuthenticated() const{
        return _c_is_authenticated;
    };      


class IAuthenticationProcedure{
    public:
        virtual AuthenticationResult authenticate() = 0;
        virtual ~IAuthenticationProcedure() = default;
};


class Client{
    private:
        IAuthenticationProcedure* _authentication_procedure;

    public:
        void set_authentication_procedure(IAuthenticationProcedure* authentication){
            _authentication_procedure = authentication;
        }

        

        void execute(){
            const AuthenticationResult result = _authentication_procedure->authenticate();
            if (result.isAuthenticated()) {
            cout << "Das Programm wird ausgeführt für " << result.getUsername() << "." << endl;
        } else {
            cout << "Das Programm konnte nicht ausgeführt werden." << endl;
        }
    }
        
};
// Wie verhalten sich die unteren 3 Klassen?
class MockAuth:public IAuthenticationProcedure
{
public:
    AuthenticationResult authenticate() override {
        return AuthenticationResult(true, "Default");
    }
};

class UsernamePassword:public IAuthenticationProcedure
{   AuthenticationResult authenticate() override{
    string username;
    string password;

    cout << "Username:" << endl;
    cin >> username;

    cout << "Password:" << endl;
    cin >> password;

    if (username == password) {
        return AuthenticationResult(true, username);
        }
        return AuthenticationResult(false);
    }

};

class Certificate:public IAuthenticationProcedure
{
    AuthenticationResult authenticate() override {
        string issuer;

        cout << "Zertifikatsaussteller:" << endl;
        cin >> issuer;

        if (issuer == "hs-esslingen") {
            return AuthenticationResult(true, "certificate.owner");
        }
        return AuthenticationResult(false);
    }
};



int main(int argc, char* argv[]) {
    Client client;

    cout << "Authentifizierung über das Authentifizierungsverfahren Mock Authentication" << endl;
    IAuthenticationProcedure* mock_authentication = new MockAuth();
    client.set_authentication_procedure(mock_authentication);
    client.execute();

    cout << "Authentifizierung über das Authentifizierungsverfahren Username Password" << endl;
    IAuthenticationProcedure* username_password = new UsernamePassword();
    client.set_authentication_procedure(username_password);
    client.execute();

    cout << "Authentifizierung über das Authentifizierungsverfahren Zertifikat" << endl;
    IAuthenticationProcedure* certificate = new Certificate();
    client.set_authentication_procedure(certificate);
    client.execute();
    return 0;
}

