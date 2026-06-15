
#include "./../std_lib_facilities.h"

struct Token {     // Take defining kind, value and name, with constructor for different use cases
	char kind;
	double value;
	string name;
	Token(char ch) :kind(ch), value(0) { }
	Token(char ch, double val) :kind(ch), value(val) { }
	Token(char ch, string s) :kind(ch), name(s) { }
        Token(string fun) :name(fun) { }
};

class Token_stream {  // to get the token from input stream
	bool full;
	Token buffer;
public:
	Token_stream() :full(0), buffer(0) { }

	Token get();
	void unget(Token t) { buffer = t; full = true; }

	void ignore(char);
};

struct Variable {            // defining variable which is used to store the name of the variables defined in the calculation
        string name;
        double value;
        char const_var;
        Variable(char c, string s, double v) : const_var(c), name(s), value(v) { }
        Variable(string n, double v) :name(n), value(v) { }
};



const char let = 'L'; // constant set aside for let
const char quit = 'Q'; // constant set aside for quiting the program
const char print = ';'; // constant set aside for printing the program
const char number = '8'; // constant set aside to define numerics
const char name = 'a'; // constant set aside for defining variable name
const char undefined = 'k'; // defined the value of k as 1000
const char define_var = '#';	 // defined now hash to define variable
const char set_val = 's'; // defined to set the value of already declared variable
const char const_variable = 'O'; // if the defined token is const
void help_instruction(){
cout << "Type 'exit' to exit" << '\n' << "Use 'let' to declare the variable\n";
cout << "Use 'const' to declare the constant\n" <<  "Use ';' to print the result\n";
}
Token Token_stream::get() // function which will do the main work like getting string, numbers, value from the buffer and 
{
	if (full) { full = false; return buffer; }
	char ch;
	cin.get(ch);
	if (ch=='\n'){return Token(print);} else {cin.unget();}
	//while (ch=='h'||ch=='H') {help_instruction(); }
	while (cin>>ch){if (ch=='H'||ch=='h'){help_instruction();} else {break;}}
	//if (ch=='H'||ch=='h'){help_instruction(); cin>>ch;}
	switch (ch) {
	case '(':
	case ')':
	case '+':
	case '-':
	case '*':
	case '/':
	case '%':
	case ';':
	case '=':
	case ',':
	//case '#':
		return Token(ch);
	case '.':
	case '0':
	case '1':
	case '2':
	case '3':
	case '4':
	case '5':
	case '6':
	case '7':
	case '8':
	case '9':
	{	cin.unget();
	double val;
	cin >> val;
	return Token(number, val);
	}
	
	default:
		if (isalpha(ch)) {
			//if (ch=='h'||ch=='H'){help_instruction(); return Token(print);}
			string s;
			s += ch;
			while (cin.get(ch) && (isalpha(ch) || isdigit(ch) || (ch=='_'))) s += ch;  // considering the digits and alphabets in the string name
			cin.unget();
			if (s=="sqrt") return Token('s');
			if (s=="pow") return Token('p');
			if (s == "let") return Token(let, s);
			if (s == "const") return Token('O');
			if (s == "quit") return Token(quit, s);	
			return Token(name, s);
		}
		error("Bad token");
	}
	return 1;
}

void Token_stream::ignore(char c) // Used in case if we use too many ';' to print the result
{
	if (full && c == buffer.kind) {
		full = false;
		return;
	}
	full = false;

	char ch;
	while (cin >> ch)
		if (ch == c) return;
}
/*
struct Variable {            // defining variable which is used to store the name of the variables defined in the calculation
	string name;
	double value;
	char const_var;
	Variable(char c, string s, double v) : const_var(c), name(s), value(v) { }
	Variable(string n, double v) :name(n), value(v) { }
};*/
/*
vector<Variable> names;   // defining vector which will store the variable kind which stores the names of the variables

double get_value(string s)  // getting the value of the xyz string from the names vector
{
	for (int i = 0; i < names.size(); ++i)
		if (names[i].name == s) {return names[i].value;}
	error("get: undefined name ", s);
	return 1;
}

void set_value(string s, double d) // setting the values
{
	for (int i = 0; i < names.size(); ++i){
		if (names[i].const_var == 'O') error("Setting values for const not allowed\n");
		if (names[i].name == s) {
			names[i].value = d;
			return;
		}}
	error("set: undefined name ", s);
}

bool is_declared(string s)  // Used to check if the variable of s string present in the names vector or not!
{
	for (int i = 0; i < names.size(); ++i)
		if (names[i].name == s) return true;
	return false;
}
*/
Token_stream ts; // initialzing token stream

double expression(); // declaring expression function
double primary(); // declaring primary function
double statement(); // declaring statement function
double calling_sqrt(){
     Token t1 = ts.get();
     if (t1.kind=='('){
     double d = expression();
     Token t2 = ts.get();
     if (t2.kind!=')') error ("')' expected");
     if (d<0) error ("You're trying to enter the negative value in the sqrt\n");
     return sqrt(d);
     }
     error("'(' expected");
     return 1;   
}

double calling_pow(){
    Token t1 = ts.get();
    if (t1.kind!='(') error("You're entering the wrong bracket\n");
    if (t1.kind=='('){
    double d = primary();
    Token t2 = ts.get();
    if (t2.kind!=',') error("You're not entering comma after the first value\n");
    int power = primary();
    int i = narrow_cast<int>(power);
    double result=1;
    for (int i=0; i<i; ++i){
    result *= d;
    }
    Token t3 = ts.get();
    if (t3.kind!=')') error("')' expected");
    return result;
    }
    return 0;
}
double declaring_const();
class Symbol_table{
    public: vector<Variable> var_table;
	    double get(string s); // Used to get the value from the var_table
            void set(string s, double d);  // Used to set the value in case of updating the value
            bool is_declared(string s); // Used to check the already declared variable
            double declare(); // Declaring new variable
};
Symbol_table table;
double Symbol_table::get(string s){
        for (int i = 0; i < table.var_table.size(); ++i)
	{
	{ if (table.var_table[i].name == s) {return table.var_table[i].value;}
	
	}}
        error("get: undefined name ", s);
        return 1;
}

void Symbol_table::set(string s, double d){
        for (int i = 0; i < table.var_table.size(); ++i){
                if (table.var_table[i].const_var == 'O') error("Setting values for const not allowed\n");
                if (table.var_table[i].name == s) {
                        table.var_table[i].value = d;
                        return;
                }}
        error("set: undefined name ", s);

}

bool Symbol_table::is_declared(string s){
        for (int i = 0; i < table.var_table.size(); ++i)
                if (table.var_table[i].name == s) return true;
        return false;

}

double Symbol_table::declare(){
        Token t = ts.get();
        if (t.kind=='O'){return declaring_const();}
//      cout << "----------------"<< t.kind << "checking\t";
        if (t.kind != 'a') error("name expected in declaration");
        string name = t.name;
        if (is_declared(name)) error(name, " declared twice");
        Token t2 = ts.get();
        if (t2.kind != '=') error("= missing in declaration of ", name);
        double d = expression();
        table.var_table.push_back(Variable(name, d));
        return d;

}



bool checking_constant(string n){
    for(int i=0; i<table.var_table.size(); ++i){if((table.var_table[i].const_var=='O')&&(table.var_table[i].name==n)) {cout << "-----" << table.var_table[i].name << '\n'; return true;}}
    return false;
}

void setting_value(string s){ // Used as assignment operator to set the value;
  // if (checking_constant) error("Cannot assign value to constant");
   Token t = ts.get();
   if (t.kind=='='){
   double d = expression();
   table.set(s, d);
   } else {ts.unget(t);}
   return;
}


double primary()   // this function is the atomic unit, will covnvert the number to + and - also do the recursion in case of '(' and return the required value!
{
	Token t = ts.get();
	switch (t.kind) {
	case '(':
	{	double d = expression();
	t = ts.get();
	if (t.kind != ')') error("'(' expected");
	return d;
	}
	case '-':
		return -primary();
	case '+':
		return +primary();
        case 's':
		{
                return calling_sqrt();
		break;
		}
        case 'p':
		{
	        return calling_pow();
		break;
		}
	case number:
		return t.value;
	case 'O':{
		 Token t1 = ts.get();
		 if (t1.kind==name){
	             if (checking_constant(t.name)){error("Constant cannot be changed");}
		     Token t2 = ts.get();
		     if (t2.kind=='='){return expression();}
		 } 
		 }
	case name:
		{ if (t.name=="helper") {help_instruction(); return 1;} 
		string n = t.name;
		setting_value(n);
		//for(int i=0; i<names.size(); ++i){if(names[i].const_var=='O') {cout << "-----" << names[i].name << '\n';}}
		
		return table.get(n);
	        }
	default:
		error("primary expected");
	
	} return 1;
}

double term() // this function will do the '*', '/'
{
	double left = primary();
	while (true) {
		Token t = ts.get();
		switch (t.kind) {
		case '*':
			left *= primary();
			break;
		case '/':
		{	double d = primary();
		if (d == 0) error("divide by zero");
		left /= d;
		break;
		}
		default:
			ts.unget(t);
			return left;
		}
	}
}

double expression() // this function will perform the '+' and '-'
{
	double left = term();
	while (true) {
		Token t = ts.get();
		switch (t.kind) {
		case '+':
			left += term();
			break;
		case '-':
			left -= term();
			break;
		default:
			ts.unget(t);
			return left;
		}
	}
}
void pushing_const_values(string s, double d){
    table.var_table.push_back(Variable(s, d));
    return;
}
/*
void pushing_k_value(){
    table.var_table.push_back(Variable("k", 1000));
    return;
}*/

double declaring_const() // used to declare the constant variable
{
    Token t = ts.get();
    if (t.kind != 'a') error ("name expected in const declaration");
    string name = t.name;
    Token t2 = ts.get();
    if (t2.kind != '=') error("= missing in const declaration of ", name);
    double d = expression();
    table.var_table.push_back(Variable('O', name, d));
    return d;
}

/*double declaration() // used to declare the variable 
{
	Token t = ts.get();
	if (t.kind=='O'){return declaring_const();}
//	cout << "----------------"<< t.kind << "checking\t";
	if (t.kind != 'a') error("name expected in declaration");
	string name = t.name;
	if (is_declared(name)) error(name, " declared twice");
	Token t2 = ts.get();
	if (t2.kind != '=') error("= missing in declaration of ", name);
	double d = expression();
	table.var_table.push_back(Variable(name, d));
	return d;
}
*/
double statement() // will run the expression or do the declaration as the token
{
	Token t = ts.get();
	switch (t.kind) {
	case let:
	//case define_var:
		//ts.unget(t);
		return table.declare();
	case 'O':{
		ts.unget(t);
                return table.declare();

	default:
		ts.unget(t);
		return expression();
	}
}}

void clean_up_mess()    // remove the extra ';' from the buffer
{
	ts.ignore(print);
}

const string prompt = "> ";
const string result = "= ";

void calculate()    // function will check the token and do the print or quit or run the statement function()
{
	while (true) try {
		cout << prompt;
		Token t = ts.get();

		while (t.kind == print) t = ts.get();
		
		if (t.kind == quit) return;
		ts.unget(t);
		cout << result << statement() << endl;
//	      	 Token t1 = ts.get();
//	         if (t1.kind=='n'){return;}
//	         else {ts.unget(t1);}
	}
	catch (runtime_error& e) {
		cerr << e.what() << endl;
		clean_up_mess();
	}
}

int main()
{
try {
	//pushing_k_value();
	calculate();
	return 0;
}
catch (exception& e) { // In case of exception
	cerr << "exception: " << e.what() << endl;
	char c;
	while (cin >> c && c != ';');
	return 1;
}
catch (...) {
	cerr << "exception\n";
	char c;
	while (cin >> c && c != ';');
	return 2;
}
}
