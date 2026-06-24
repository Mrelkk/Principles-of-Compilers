#include <bits/stdc++.h>
using namespace std;

enum TokenType {//种别码
    ID=1,
    NUM=2,
    OP=3,
    DELIM=4,
    END=5
};

struct Token{//词元
    TokenType type;
    string value;
    Token(TokenType t, string v): type(t), value(v) {}
    Token() {}
};

struct Quadruple{//四元式
    string op;
    string arg1;
    string arg2;
    string result;
    Quadruple(string o, string a1, string a2, string r): op(o), arg1(a1), arg2(a2), result(r) {}
    Quadruple() {}
};

struct ASTNode{//抽象语法树节点
    string type;   // "NUM", "ID", "ADD", "SUB", "MUL", "DIV", "UMINUS", "ASSIGN"
    string value;
    string place;  // 变量名
    ASTNode* left;
    ASTNode* right;
    ASTNode(string t, string v = "") : type(t), value(v), place(""), left(nullptr), right(nullptr) {}
};

class Calculator {
private:
    vector<Token> tokens;           //词元列表
    vector<ASTNode*> astStack;      //语法分析中结点栈
    vector<int> stateStack;         //状态栈
    vector<string> trace;           //状态栈分析过程
    vector<Quadruple> quadruples;   //四元式列表
    vector<string>errorMessages;    //错误信息列表
    unordered_map<string, long double> symTable; //符号表
    ASTNode* root;                  //语法树根节点
    string finalPlace;              //最终结果存放位置
    int tempVarCount;               //临时变量计数器
    string input;                   //输入的表达式

    //SLR(1)分析表
    const int ACTION[22][10]={
        // +   -   *   /   (   )   id  num #   =
        {  0,  8,  0,  0,  6,  0,  3,  7,  0,  0 }, // 0
        {  0,  0,  0,  0,  0,  0,  0,  0, -999,0 }, // 1
        {  9, 10,  0,  0,  0,  0,  0,  0, -1,  0 }, // 2
        {-10,-10,-10,-10,  0,-10,  0,  0,-10, 11 }, // 3
        { -5, -5, 12, 13,  0, -5,  0,  0, -5,  0 }, // 4
        { -8, -8, -8, -8,  0, -8,  0,  0, -8,  0 }, // 5
        {  0,  8,  0,  0,  6,  0,  3,  7,  0,  0 }, // 6
        {-11,-11,-11,-11,  0,-11,  0,  0,-11,  0 }, // 7
        {  0,  8,  0,  0,  6,  0,  3,  7,  0,  0 }, // 8
        {  0,  8,  0,  0,  6,  0,  3,  7,  0,  0 }, // 9
        {  0,  8,  0,  0,  6,  0,  3,  7,  0,  0 }, // 10
        {  0,  8,  0,  0,  6,  0,  3,  7,  0,  0 }, // 11
        {  0,  8,  0,  0,  6,  0,  3,  7,  0,  0 }, // 12
        {  0,  8,  0,  0,  6,  0,  3,  7,  0,  0 }, // 13
        {  9, 10,  0,  0,  0, 21,  0,  0,  0,  0 }, // 14
        {-12,-12,-12,-12,  0,-12,  0,  0,-12,  0 }, // 15
        { -3, -3, 12, 13,  0, -3,  0,  0, -3,  0 }, // 16
        { -4, -4, 12, 13,  0, -4,  0,  0, -4,  0 }, // 17
        {  9, 10,  0,  0,  0,  0,  0,  0, -2,  0 }, // 18
        { -6, -6, -6, -6,  0, -6,  0,  0, -6,  0 }, // 19
        { -7, -7, -7, -7,  0, -7,  0,  0, -7,  0 }, // 20
        { -9, -9, -9, -9,  0, -9,  0,  0, -9,  0 }  // 21
    };
    const int GOTO[22][4]={
        //E  T  F  S
        { 2, 4, 5, 1 }, // 0
        {-1,-1,-1, -1}, // 1
        {-1,-1,-1, -1}, // 2
        {-1,-1,-1, -1}, // 3
        {-1,-1,-1, -1}, // 4
        {-1,-1,-1, -1}, // 5
        {14, 4, 5, -1}, // 6
        {-1,-1,-1, -1}, // 7
        {-1,-1,15, -1}, // 8
        {-1,16, 5, -1}, // 9
        {-1,17, 5, -1}, // 10
        {18, 4, 5, -1}, // 11
        {-1,-1,19, -1}, // 12
        {-1,-1,20, -1}, // 13
        {-1,-1,-1, -1}, // 14
        {-1,-1,-1, -1}, // 15
        {-1,-1,-1, -1}, // 16
        {-1,-1,-1, -1}, // 17
        {-1,-1,-1, -1}, // 18
        {-1,-1,-1, -1}, // 19
        {-1,-1,-1, -1}, // 20
        {-1,-1,-1, -1}  // 21
    };
    //产生式左部对应E:0、T:1、F:2、S:3
    const int RULE_LHS[13]={0,3,3,0,0,0,1,1,1,2,2,2,2};
    //产生式右部长度
    const int RULE_LEN[13]={0,1,3,3,3,1,3,3,1,3,1,1,2};

    bool tookenize(){               //词法分析
        tokens.clear();
        errorMessages.clear();
        string current="";
        int len=input.size();
        for(int i=0;i<len;){
            char ch=input[i];
            if(isspace(ch)){        //跳过空白字符
                i++;
                continue;
            }
            if(isalpha(ch)){        //标识符
                current="";
                while(i<len&&(isalnum(input[i]))){
                    current+=input[i++];
                }
                tokens.push_back(Token(ID,current));
                continue;
            }
            if(isdigit(ch)){        //数字
                current="";
                bool hasDot=false;
                while(i<len&&(isdigit(input[i])||(input[i]=='.'&&!hasDot))){
                    if(input[i]=='.'){
                        hasDot=true;
                    }
                    current+=input[i++];
                }
                tokens.push_back(Token(NUM,current));
                continue;
            }
            if(strchr("+-*/=()",ch)){//运算符和分隔符
                if(strchr("+-*/=",ch)){
                    tokens.push_back(Token(OP,string(1,ch)));
                }else{
                    tokens.push_back(Token(DELIM,string(1,ch)));
                }
                i++;
                continue;
            }
            //非法字符
            errorMessages.push_back("词法错误：非法字符 '"+string(1,ch)+"'");
            return false;
        }
        tokens.push_back(Token(END,"#"));
        return true;
    }

    int getCol(Token tok){           //获取终结符在action表的列索引
        if(tok.type==OP){
            if(tok.value=="+") return 0;
            if(tok.value=="-") return 1;
            if(tok.value=="*") return 2;
            if(tok.value=="/") return 3;
            if(tok.value=="=") return 9;
        }
        if(tok.type==DELIM){
            if(tok.value=="(") return 4;
            if(tok.value==")") return 5;
        }
        if(tok.type==ID) return 6;
        if(tok.type==NUM) return 7;
        if(tok.type==END) return 8;
        return -1;
    }

    string newTemp(){              //生成新临时变量
        return "t"+to_string(++tempVarCount);
    }

    void reduceByRule(int rule){    //归约处理
        int len=RULE_LEN[rule];
        vector<ASTNode*> children;
        for(int i=0;i<len;i++){
            children.push_back(astStack.back());
            astStack.pop_back();
            stateStack.pop_back();
        }
        reverse(children.begin(),children.end());
        ASTNode* node=nullptr;
        string place="";
        switch(rule) {
        case 1: { // S -> E
            node = children[0];
            place = node->place;
            finalPlace = place;
            break;
        }
        case 2: { // S -> id = E
            string idName = children[0]->value; // id 结点的 value
            place = idName;
            // 生成赋值四元式 (=, E.place, _, idName)
            quadruples.push_back(Quadruple("=", children[2]->place, "", idName));
            node = new ASTNode("ASSIGN", idName);
            node->left = children[0];
            node->right = children[2];
            node->place = idName;
            finalPlace = idName;
            break;
        }
        case 3: { // E -> E + T
            place = newTemp();
            quadruples.push_back(Quadruple("+", children[0]->place, children[2]->place, place));
            node = new ASTNode("ADD");
            node->left = children[0];
            node->right = children[2];
            node->place = place;
            break;
        }
        case 4: { // E -> E - T
            place = newTemp();
            quadruples.push_back(Quadruple("-", children[0]->place, children[2]->place, place));
            node = new ASTNode("SUB");
            node->left = children[0];
            node->right = children[2];
            node->place = place;
            break;
        }
        case 5: { // E -> T
            node = children[0];
            place = node->place;
            break;
        }
        case 6: { // T -> T * F
            place = newTemp();
            quadruples.push_back(Quadruple("*", children[0]->place, children[2]->place, place));
            node = new ASTNode("MUL");
            node->left = children[0];
            node->right = children[2];
            node->place = place;
            break;
        }
        case 7: { // T -> T / F
            place = newTemp();
            quadruples.push_back(Quadruple("/", children[0]->place, children[2]->place, place));
            node = new ASTNode("DIV");
            node->left = children[0];
            node->right = children[2];
            node->place = place;
            break;
        }
        case 8: { // T -> F
            node = children[0];
            place = node->place;
            break;
        }
        case 9: { // F -> ( E )
            node = children[1]; // 括号内 E
            place = node->place;
            break;
        }
        case 10: { // F -> id
            string idName = children[0]->value;
            place = idName;
            node = new ASTNode("ID", idName);
            node->place = idName;
            break;
        }
        case 11: { // F -> num
            string numVal = children[0]->value;
            place = newTemp();
            quadruples.push_back(Quadruple("=", numVal, "", place)); // 将常数显式存入临时变量
            node = new ASTNode("NUM", numVal);
            node->place = place;
            break;
        }
        case 12: { // F -> - F
            place = newTemp();
            quadruples.push_back(Quadruple("uminus", children[1]->place, "", place));
            node = new ASTNode("UMINUS");
            node->left = children[1];
            node->place = place;
            break;
        }
        default: break;
        }
        //将新生成的非终结符结点压栈
        //对应规则左部 E:0、T:1、F:2、S:3
        int lhs = RULE_LHS[rule];
        int topState=stateStack.back();
        int nextState=GOTO[topState][lhs];
        if(nextState==-1){
            errorMessages.push_back("内部错误：GOTO表无效状态转移");
            return;
        }
        stateStack.push_back(nextState);
        astStack.push_back(node);
    }

    bool parse(){                   //语法分析
        //清空旧状态
        while(!astStack.empty()){
            delete astStack.back();
            astStack.pop_back();
        }
        stateStack.clear();
        quadruples.clear();
        trace.clear();
        root=nullptr;
        finalPlace="";
        tempVarCount=0;
        stateStack.push_back(0);

        int idx=0;
        while(true){
            int state=stateStack.back();
            Token tok=tokens[idx];
            int col=getCol(tok);
            if(col==-1){        //理论上应该不会进入此报错
                errorMessages.push_back("语法错误：意外的终结符 '"+tok.value+"'");
                return false;
            }
            int act=ACTION[state][col];
            if(act==-999){//acc
                trace.push_back("接受");
                if(!astStack.empty()){
                    root=astStack.back();
                }
                return true;
            }else if(act>0){//移进
                ASTNode* leaf=nullptr;
                if(tok.type==ID){
                    leaf=new ASTNode("ID",tok.value);
                }else if(tok.type==NUM){
                    leaf=new ASTNode("NUM",tok.value);
                }else{
                    leaf=new ASTNode(string(1,tok.value[0]),tok.value);
                }
                astStack.push_back(leaf);
                stateStack.push_back(act);
                trace.push_back("移进 '"+tok.value+"'");
                idx++;
            }else if(act<0){//归约
                int rule=-act;
                if(rule<1||rule>12){
                    errorMessages.push_back("内部错误：无效的归约编号 "+to_string(rule));
                    return false;
                }
                reduceByRule(rule);
                trace.push_back("归约 规则"+to_string(rule));
            }else{
                errorMessages.push_back("语法错误：在 '"+tok.value+"' 处无法匹配");
                return false;
            }
        }
        return false;
    }

    bool isNumber(const string& s){       //判断字符串是否为数字
        char* end=nullptr;
        strtold(s.c_str(),&end);
        return end!=nullptr&&*end=='\0';
    }

    long double getValue(const string& s){       //从符号表或立即数获取值
        if(isNumber(s)){
            return strtold(s.c_str(),nullptr);
        }
        auto it=symTable.find(s);
        if(it==symTable.end()){
            errorMessages.push_back("运行时错误：未定义变量 '"+s+"'");
            return 0;
        }
        return it->second;
    }

    long double execute(){          //四元式执行
        if(!errorMessages.empty()){
            return 0;
        }
        if(quadruples.empty()&&finalPlace.empty()){
            errorMessages.push_back("没有四元式可执行");
            return 0;
        }
        //遍历四元式执行
        for(auto& q:quadruples){
            if(q.op=="+"){
                symTable[q.result]=getValue(q.arg1)+getValue(q.arg2);
            }else if(q.op=="-"){
                symTable[q.result]=getValue(q.arg1)-getValue(q.arg2);
            }else if(q.op=="*"){
                symTable[q.result]=getValue(q.arg1)*getValue(q.arg2);
            }else if(q.op=="/"){
                long double d2=getValue(q.arg2);
                if(d2==0){
                    errorMessages.push_back("运行时错误：除零错误");
                    return 0;
                }
                symTable[q.result]=getValue(q.arg1)/d2;
            }else if(q.op=="uminus"){
                symTable[q.result]=-getValue(q.arg1);
            }else if(q.op=="="){
                if(isNumber(q.arg1)){
                    symTable[q.result]=strtold(q.arg1.c_str(),nullptr);
                }else{
                    symTable[q.result]=getValue(q.arg1);
                }
            }else{
                errorMessages.push_back("未知四元式操作："+q.op);
                return 0;
            }
        }
        if(finalPlace.empty()){
            errorMessages.push_back("无法确定最终结果存放位置");
            return 0;
        }
        return getValue(finalPlace);
    }

public:
    Calculator(const string& input):input(input),tempVarCount(0),root(nullptr){}
    Calculator():tempVarCount(0),root(nullptr){}
    ~Calculator(){
        for(auto node:astStack){
            delete node;
        }
    }
    void setInput(const string& in){ input=in; }
    bool run(){
        if(!tookenize()){
            return false;
        }
        if(!parse()){
            return false;
        }
        if(execute()==0&&!errorMessages.empty()){
            return false;
        }
        return true;
    }
    vector<Token> getTokens(){ return tokens; }
    vector<Quadruple> getQuadruples(){ return quadruples; }
    ASTNode* getAST(){ return root; }
    unordered_map<string, long double> getSymTable(){ return symTable; }
    vector<string> getErrors(){ return errorMessages; }
    vector<string> getTrace(){ return trace; }
    long double getResult(){
        if(finalPlace.empty()){
            errorMessages.push_back("无法确定最终结果存放位置");
            return 0;
        }
        return getValue(finalPlace);
    }
    void printTokens() {
        cout << "\n====== 二元式序列 (种别码, 属性值) ======" << endl;
        for (auto& t : tokens) {
            cout << "(" << t.type << ", " << t.value << ") ";
        }
        cout << endl;
    }
    void printAST(ASTNode* node, int depth = 0) {
        if (!node) return;
        string indent(depth * 2, ' ');
        cout << indent << "[" << node->type;
        if (!node->value.empty()) cout << ":" << node->value;
        if (!node->place.empty()) cout << " (place=" << node->place << ")";
        cout << "]" << endl;
        if (node->left) printAST(node->left, depth + 1);
        if (node->right) printAST(node->right, depth + 1);
    }
    void printTrace() {
        cout << "\n====== 状态栈分析过程 ======" << endl;
        for (auto& step : trace) {
            cout << step << endl;
        }
    }
    void printQuads() {
        cout << "\n====== 四元式序列 ======" << endl;
        for (int i = 0; i < (int)quadruples.size(); i++) {
            auto& q = quadruples[i];
            cout << i << ": (" << q.op << ", " << q.arg1 << ", " << q.arg2 << ", " << q.result << ")" << endl;
        }
    }
    void printSymbols() {
        cout << "\n====== 符号表 ======" << endl;
        for (auto& p : symTable) {
            if (p.first[0] == 't') continue;
            cout << p.first << " = " << p.second << endl;
        }
    }
    void printErrors() {
        if (errorMessages.empty()) {
            cout << "\n====== 错误报告 ======" << endl;
            cout << "无错误" << endl;
            return;
        }
        cout << "\n====== 错误报告 ======" << endl;
        for (auto& e : errorMessages) {
            cout << "[Error] " << e << endl;
        }
    }
    void printResult() {
        if (!errorMessages.empty()) {
            cout << "\n无法计算结果，存在错误。" << endl;
            return;
        }
        long double result = getResult();
        if (!errorMessages.empty()) {
            cout << "\n无法计算结果，存在错误。" << endl;
            return;
        }
        cout << "\n最终结果: " << result << endl;
    }
};