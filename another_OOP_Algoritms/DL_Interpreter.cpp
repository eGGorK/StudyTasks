#include<vector>
#include<memory>
#include<sstream>
#include<iterator>
#include<typeinfo>
#include<string>
#include<iostream>
#include<set>
#include<map>
#include<unordered_map>


using namespace std;

const set<string> keywords = {"val", "var", "if", "then", "else",
						"let", "function", "call", "add", "in", "set", "block"};

bool is_keyword (const string &str) {
	return keywords.find(str) != keywords.end();
}

class syntax_error : public exception {
	const char* msg;

	public:
	syntax_error (const char* msg) : msg(msg) {}
	
	const char *what() {
		return msg;
	}
};

class no_open_brace : public syntax_error {
	public:
	no_open_brace () : syntax_error("no open brace") {}
};

class Expression;
int getValue(shared_ptr<Expression> e);

class Scope {
	unordered_map<string, shared_ptr<Expression>> map;

	public:

	Scope() : map() {}
	Scope(const Scope *parent) : map(parent->map) {}

	void addVar (const string &id, shared_ptr<Expression> e) {
		map[id] = e;
	}

	shared_ptr<Expression> fromScope(const string &id) const {
		return map.at(id);
	}

	void print() const ;
};

class Expression {
	public:

	virtual shared_ptr<Expression> eval (Scope &scope) = 0;

	shared_ptr<Expression> eval() {
		Scope scope;
		return this->eval(scope);
	}

	virtual void print(ostream &os) const = 0;
	void print() const {
		this->print(cout);
	}

	friend ostream& operator<<(ostream& os, const Expression *e) {
		e->print (os);
		return os;
	}

};

class Val : public Expression {
	const int value;

	public:

	Val(int value) : value(value) {}

	shared_ptr<Expression> eval (Scope &scope) override {
		return make_shared<Val>(value);
	}

	int getValue() {
		return value;
	}

	void print(ostream &os) const override {
		os << "(val " << value << ")";
	}
};

int getValue(shared_ptr<Expression> e) {
	shared_ptr<Val> val = dynamic_pointer_cast<Val>(e);
	if (val != nullptr) {
		return val->getValue();
	}
	throw exception();
}

class Var : public Expression {
	const string value;

	public:
	Var(const string &value) : value(value) {};

	shared_ptr<Expression> eval (Scope &scope) override {
		return scope.fromScope(value);
	}

	const string getValue() const {
		return value;
	}
	
	void print(ostream &os) const override {
		os << "(var " << value << ")";
	}
};

const string getId(shared_ptr<Expression> e) {
	shared_ptr<Var> var = dynamic_pointer_cast<Var>(e);
	if (var != nullptr) {
		return var->getValue();
	}
	throw exception();
}

class Add : public Expression {
	shared_ptr<Expression> e1, e2;

	public:
	Add (shared_ptr<Expression> e1, shared_ptr<Expression> e2) : e1(e1), e2(e2) {}

	shared_ptr<Expression> eval (Scope &scope) override {
		return make_shared<Val>
			((getValue(e1->eval(scope)) + getValue(e2->eval(scope))));
	}

	void print(ostream &os) const override {
		os << "(add " << e1 << " " << e2 <<")";
	}
};

class If : public Expression {
	shared_ptr<Expression> e1, e2, et, ee;

	public:
	If (shared_ptr<Expression> e1, shared_ptr<Expression> e2,
		shared_ptr<Expression> et, shared_ptr<Expression> ee) :
		e1(e1), e2(e2), et(et), ee(ee) {}

	shared_ptr<Expression> eval (Scope &scope) override {
		if (getValue(e1->eval(scope)) > getValue(e2->eval(scope))) {
			return et->eval(scope);
		} else {
			return ee->eval(scope);
		}
	}

	void print(ostream &os) const override {
		os << "(if " << e1 << " " << e2 << " then " << et << " else " << ee << ")";
	}
};

class Let : public Expression {
	shared_ptr<Expression> ev, eb;
	const string id;

	public:
	Let (const string &id, shared_ptr<Expression> ev, shared_ptr<Expression> eb) :
		id(id), ev(ev), eb(eb) {}
	
	shared_ptr<Expression> eval (Scope &scope) override {
		Scope local_scope (scope);
		local_scope.addVar(id, ev->eval(scope));
		return eb->eval(local_scope);
	}

	void print(ostream &os) const override {
		os << "(let " << id << " = " << ev << " in " << eb << ")";
	}
};

class Function : public Expression {
	shared_ptr<Expression> e;
	const string id;
	Scope *scope;

	public:
	Function (const string &id, shared_ptr<Expression> e) : id(id), e(e),
		scope(nullptr) {}

	shared_ptr<Expression> eval (Scope &scope) override {
		if (this->scope == nullptr) {
			this->scope = &scope;
		}
		return make_shared<Function>(id ,e);
	}

	Scope getScope() const {
		return Scope(scope);
	}

	const string getId() const {
		return id;
	}

	shared_ptr<Expression> getBody() const {
		return e;
	}
	
	void print(ostream &os) const override {
		os << "(function " << id << " " << e << ")";
	}
};

class Call : public Expression {
	shared_ptr<Expression> fun, arg;

	public:
	Call (shared_ptr<Expression> fun, shared_ptr<Expression> arg) : fun(fun), arg(arg) {}

	shared_ptr<Expression> eval (Scope &scope) override {
		shared_ptr<Var> var = dynamic_pointer_cast<Var>(fun);
		shared_ptr<Function> f = dynamic_pointer_cast<Function>(fun);
		if (var != nullptr) {
			shared_ptr<Expression> buf = scope.fromScope(var->getValue());
			shared_ptr<Function> f = dynamic_pointer_cast<Function>(buf);
			if (f!= nullptr) {
				shared_ptr<Expression> body = 
					(dynamic_pointer_cast<Function>(f->eval(scope)))->getBody();
				Scope local_scope = f->getScope();
				local_scope.addVar(f->getId(), arg->eval(scope));
				return body->eval(local_scope);
			} else {
				throw exception();
			}
		} else if (f != nullptr) {
			shared_ptr<Expression> body =
					(dynamic_pointer_cast<Function>(f->eval(scope)))->getBody();
			Scope local_scope = f->getScope();
			local_scope.addVar(f->getId(), arg->eval(scope));
			return body->eval(local_scope);
		} else {
			throw exception();
		}
	}
	
	void print(ostream &os) const override {
		os << "(call " << fun << " " << arg << ")";
	}
};

class Set : public Expression {
	shared_ptr<Expression> e;
	const string id;

	public:
	Set (const string &id, shared_ptr<Expression> e) : id(id), e(e) {}

	shared_ptr<Expression> eval (Scope &scope) override {
		scope.addVar(id ,e->eval(scope));
		return make_shared<Set>(id ,e);
	}
	
	void print(ostream &os) const override {
		os << "(set " << id << " " << e << ")";
	}
};

class Block : public Expression {
	vector<shared_ptr<Expression>> exps;

	public:
	Block (vector<shared_ptr<Expression>> exps) : exps(exps) {}

	shared_ptr<Expression> eval (Scope &scope) override {
		auto iter = exps.begin();
		shared_ptr<Expression> last;
		for (;iter != exps.end();iter++) {
			last = iter->get()->eval(scope);
		}
		return last;
	}
	
	void print(ostream &os) const override {
		os << "(block ... ";
	}
};

enum lex_type
{ INT, OBRACE, CBRACE, ID, KEYWORD, ASSIGN, EOL };

struct Lexem {
	lex_type type;
	string value;

	Lexem (lex_type type, const string &value) {
		this->type = type;
		this->value = value;
	}
};

Lexem next_lex (istreambuf_iterator<char> &iter) {
	string lex = "";
	while (*iter != '\0' && isspace(*iter)) iter++;
	if (iter == istreambuf_iterator<char>()) {
		return Lexem (EOL, lex);
    }
	if (isdigit (*iter) || *iter == '-') {
		if (*iter == '-') lex += *(iter++);
		while (isdigit (*iter)) {
			lex += *(iter++);
		}
		return Lexem (INT, lex);
    }
    if (isalpha (*iter)) {
    	while (isalnum (*iter) || (*iter) == '_') {
    		lex += *(iter++);
    	}
    	if (is_keyword(lex)) {
    		return Lexem(KEYWORD, lex);
    	} else {
    		return Lexem(ID, lex);
    	}
    }
    if (*iter == '(') {
    	lex += *(iter++);
    	return Lexem (OBRACE, lex);
    }
    if (*iter == ')') {
    	lex += *(iter++);
    	return Lexem (CBRACE, lex);
    }
    if (*iter == '=') {
    	lex += *(iter++);
    	return Lexem (ASSIGN, lex);
    }
	return Lexem (EOL, lex);
}

shared_ptr<Expression> parse(istreambuf_iterator<char> &iter) {
	shared_ptr<Expression> result;

	Lexem lex = next_lex(iter);
	if (lex.type != OBRACE) {
		throw no_open_brace ();
	}

	lex = next_lex(iter);
	if (lex.type != KEYWORD) {
		throw syntax_error ("(not a keyword)");
	}

	if (lex.value == "val") {
		lex = next_lex(iter);
		if (lex.type != INT) {
			throw syntax_error ("(not a integer)");
		}
		result = make_shared<Val>(stoi(lex.value));
	} else if (lex.value == "var") {
		lex = next_lex(iter);
		if (lex.type != ID) {
			throw syntax_error ("(not a id)");
		}
		result = make_shared<Var>(lex.value);
	} else if (lex.value == "add") {
		shared_ptr<Expression> e1, e2;
		e1 = parse(iter);
		e2 = parse(iter);
		result = make_shared<Add>(e1, e2);
	} else if (lex.value == "if") {
		shared_ptr<Expression> e1, e2, et, ee;
		e1 = parse(iter);
		e2 = parse(iter);
		lex = next_lex (iter);
		if (lex.value != "then") {
			throw syntax_error ("(not a then)");
		}
		et = parse(iter);
		lex = next_lex (iter);
		if (lex.value != "else") {
			throw syntax_error ("(not a else)");
		}
		ee = parse(iter);
		result = make_shared<If>(e1, e2, et, ee);
	} else if (lex.value == "let") {
		shared_ptr<Expression> e1, e2;
		lex = next_lex (iter);
		if (lex.type != ID) {
			throw syntax_error ("(not a id)");
		}
		string id = lex.value;
		lex = next_lex(iter);
		if (lex.type != ASSIGN) {
			throw syntax_error ("(not a = )");
		}
		e1 = parse(iter);
		lex = next_lex(iter);
		if (lex.value != "in") {
			throw syntax_error ("(not a in)");
		}
		e2 = parse(iter);
		result = make_shared<Let>(id, e1, e2);
	} else if (lex.value == "function") {
		shared_ptr<Expression> e;
		lex = next_lex (iter);
		if (lex.type != ID) {
			throw syntax_error ("(not a id)");
		}
		string id = lex.value;
		e = parse(iter);
		result = make_shared<Function>(id, e);
	} else if (lex.value == "call") {
		shared_ptr<Expression> e1, e2;
		e1 = parse(iter);
		e2 = parse(iter);
		result = make_shared<Call>(e1, e2);
	} else if (lex.value == "set") {
		shared_ptr<Expression> e;
		lex = next_lex (iter);
		if (lex.type != ID) {
			throw syntax_error ("(not a id)");
		}
		string id = lex.value;
		e = parse(iter);
		result = make_shared<Set>(id, e);
	} else if (lex.value == "block") {
		vector<shared_ptr<Expression>> v;
		for(;;) {
			try {
				v.push_back(parse(iter));
			} catch (no_open_brace e) {
				return make_shared<Block>(v);
			}
		}
	}

	lex = next_lex(iter);
	if (lex.type != CBRACE) {
		throw syntax_error ("(no a closed brace)");
	}

	return result;
}

int main () {
	istreambuf_iterator<char> iter{cin};

	try {
		shared_ptr<Expression> e = parse(iter);
		cout << e->eval() << endl;
	} catch (exception e) {
		cout << "ERROR" <<  endl;
		cerr << e.what() << endl;
	}
}
