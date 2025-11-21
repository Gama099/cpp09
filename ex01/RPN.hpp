#ifndef RPN
#define RPN


#include <iostream>
#include <stack>
#include <string>
#include <vector>


class Rpn
{
private:
	std::stack<int>		_st;
	std::string			_input;

public:

	Rpn();
	Rpn(const Rpn& other);
	Rpn& operator=(const Rpn& other);
	~Rpn();

	bool isOperator( char c );
	void parse(std::string input);
	void calculate();
	


	//canonic form
	// Rpn() {}
	// Rpn(const Rpn& other) { *this = other; }
	// Rpn& operator=(const Rpn& other) {
	// 	if (this != &other) {
	// 		this->_st = other._st;
	// 		this->_input = other._input;
	// 	}
	// 	return *this;
	// }
	// ~Rpn() {}

	// bool isOperator( char c ){
	// 	return (c == '+' || c == '*' || c == '-' || c == '/');
	// }
	// void parse(std::string input){
	// 	if (input.empty() || input.size() == 1)
	// 		throw std::runtime_error("Error");
	// 	for (size_t i = 0; i < input.size(); i++){
	// 		if (i == input.size() - 1 && (std::isdigit(input[i]) || isOperator(input[i]) ))
	// 			_input.push_back(input[i]);
	// 		else if (std::isdigit(input[i]) && std::isspace(input[i + 1]))
	// 			_input.push_back(input[i]);
	// 		else if ( isOperator(input[i]) && std::isspace(input[i + 1]))
	// 			_input.push_back(input[i]);
	// 		else if (std::isspace(input[i]))
	// 			continue;
	// 		else
	// 			throw std::runtime_error("Error");
	// 	}
	// }


	// void calculate(){
	// 	for (size_t i = 0; i < _input.size(); i++){
	// 		if (isOperator(_input[i])){
	// 			if (_st.size() < 2)
	// 					throw std::runtime_error("Error");
	// 			if (_input[i] == '+'){
	// 				int sum = _st.top();
	// 				_st.pop();
	// 				sum += _st.top();
	// 				_st.pop();
	// 				_st.push(sum);
	// 			}
	// 			else if (_input[i] == '-'){
	// 				int diff = _st.top();
	// 				_st.pop();
	// 				diff = _st.top() - diff;
	// 				_st.pop();
	// 				_st.push(diff);
	// 			}
	// 			else if (_input[i] == '*'){
	// 				int mul = _st.top();
	// 				_st.pop();
	// 				mul *= _st.top();
	// 				_st.pop();
	// 				_st.push(mul);
	// 			}
	// 			else if (_input[i] == '/'){
	// 				int div = _st.top();
	// 				_st.pop();
	// 				if (div == 0)
	// 					throw std::runtime_error("Error");
	// 				div = _st.top() / div;
	// 				_st.pop();
	// 				_st.push(div);
	// 			}
	// 		}
	// 		else {
	// 			_st.push(_input[i] - '0');
	// 		}
	// 	}
	// 	if (_st.size() == 1)
	// 		std::cout << _st.top() << std::endl;
	// 	else
	// 		throw std::runtime_error("Error");
	// }

};

//top
#endif