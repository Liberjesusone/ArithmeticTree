#include <stack>
#include <iostream>
#include <Parser.hpp>

#include <Scanner.hpp>
#include <Token.hpp>

Parser::Parser(std::string_view expression)
    : suffix_expression{build_suffix_expression(expression)}
{
    // Empty
}

long Parser::evaluate_integer(ArithmNode* node) noexcept
{
    return std::stol(node->get_key().value);              
}

long Parser::evaluate_addition(ArithmNode* node) noexcept
{
    auto lchild = node->get_lchild();
    auto rchild = node->get_rchild();       //Obtengo los punteros directos

    auto l_child_arithm_node = std::dynamic_pointer_cast<ArithmNode>(lchild);
    auto r_child_arithm_node = std::dynamic_pointer_cast<ArithmNode>(rchild);   //Los casteo a su forma arithmética

    return l_child_arithm_node->eval() + r_child_arithm_node->eval();
}

long Parser::evaluate_subtraction(ArithmNode* node) noexcept
{
    auto lchild = node->get_lchild();
    auto rchild = node->get_rchild();       //Obtengo los punteros directos

    auto l_child_arithm_node = std::dynamic_pointer_cast<ArithmNode>(lchild);
    auto r_child_arithm_node = std::dynamic_pointer_cast<ArithmNode>(rchild);   //Los casteo a su forma arithmética

    return l_child_arithm_node->eval() - r_child_arithm_node->eval();
}

long Parser::evaluate_multiplication(ArithmNode* node) noexcept
{
    auto lchild = node->get_lchild();
    auto rchild = node->get_rchild();       //Obtengo los punteros directos

    auto l_child_arithm_node = std::dynamic_pointer_cast<ArithmNode>(lchild);
    auto r_child_arithm_node = std::dynamic_pointer_cast<ArithmNode>(rchild);   //Los casteo a su forma arithmética

    return l_child_arithm_node->eval() * r_child_arithm_node->eval();
}

long Parser::evaluate_division(ArithmNode* node)
{
    if (node->is_leaf()) 
    {
        throw std::runtime_error{"Evaluating Division without operands"};   
    }

    auto lchild = node->get_lchild();
    auto rchild = node->get_rchild();       //Obtengo los punteros directos

    auto l_child_arithm_node = std::dynamic_pointer_cast<ArithmNode>(lchild);
    auto r_child_arithm_node = std::dynamic_pointer_cast<ArithmNode>(rchild);   //Los casteo a su forma arithmética

    if (l_child_arithm_node == nullptr || r_child_arithm_node == nullptr)  //Si no se castearon es por que no son longs
    {
        throw std::runtime_error{"Evaluating Division of non-integers"};
    } 

    long denominator =  r_child_arithm_node->eval();
    if (denominator == 0L) // Division by zero
    {
        throw std::runtime_error{"Division by zero"};
    } 

    return l_child_arithm_node->eval() / denominator;
}

long Parser::evaluate_module(ArithmNode* node)
{
    if (node->is_leaf()) 
    {
        throw std::runtime_error{"Evaluating Module without operands"};
    }

    auto lchild = node->get_lchild();
    auto rchild = node->get_rchild();       //Obtengo los punteros directos

    auto l_child_arithm_node = std::dynamic_pointer_cast<ArithmNode>(lchild);
    auto r_child_arithm_node = std::dynamic_pointer_cast<ArithmNode>(rchild);   //Los casteo a su forma arithmética

    if (l_child_arithm_node == nullptr || r_child_arithm_node == nullptr)  //Si no se castearon es por que no son longs
    {
        throw std::runtime_error{"Evaluating Module of non-integers"};
    } 

    long denominator =  r_child_arithm_node->eval();
    if (denominator == 0L) // Division by zero
    {
        throw std::runtime_error{"Division by zero"}; 
    }

    return l_child_arithm_node->eval() % denominator;
}

bool Parser::validate_parenthesis(std::string_view expression) noexcept
{
    if (expression.empty()) // Si la expresión está vacía
    {
        return true;
    }

    int brackets_count = 0;            
    int square_b_c = 0;
    int curly_b_c = 0;

    for (const auto& my_char : expression)
    {
        switch (my_char)
        {
            case '(': ++brackets_count; break;
            case ')': --brackets_count; break;
            case '[': ++square_b_c; break;
            case ']': --square_b_c; break;
            case '{': ++curly_b_c; break;
            case '}': --curly_b_c; break;
        }
    }

    return brackets_count == 0 && square_b_c == 0 && curly_b_c == 0;    
}

std::vector<Token> Parser::Parser::build_suffix_expression(std::string_view expression)
{
    if (!validate_parenthesis(expression))
    {
        throw std::runtime_error{"Parenthesis don't match"};
    }

    // Rectificamos que la expression infija sea valida    
    Scanner scanner_for_infix{expression};                 // Creamos el scanner para obtener los tokens
    Token previous_token = {TokenType::Unknown, ""};       // Para llevar registro del token anterior
    Token token = scanner_for_infix.get_next_token();      // Obtenemos el primer token
    Token next_token = scanner_for_infix.get_next_token(); // Y el que le sigue 
    
    while (token.first != TokenType::EoF)                 // Mientras no sea el fin de la cadena
    {
        // Validación de token desconocido
        if (token.first == TokenType::Unknown)
        {
            throw std::runtime_error{"Unknown token"};
        }

        // Validación de paréntesis izquierdo con operadores
        else if (token.first == TokenType::LParen)
        {
            // Validamos que no haya operadores inválidos después del paréntesis izquierdo o un parentesis derecho antes
            bool is_operator = next_token.first == TokenType::Mul ||
                               next_token.first == TokenType::Div ||
                               next_token.first == TokenType::Mod;

            if (is_operator)
            {
                throw std::runtime_error{"Invalid operator after '('"};
            }
            if (previous_token.first == TokenType::RParen)
            {
                throw std::runtime_error{"')' can't be before '('"};
            }
        }
    
        // Validación de paréntesis derecho
        else if (token.first == TokenType::RParen)
        {
            // Verificamos que el token anterior no sea un operador
            bool is_operator = previous_token.first == TokenType::Add ||
                               previous_token.first == TokenType::Sub ||
                               previous_token.first == TokenType::Mul ||
                               previous_token.first == TokenType::Div ||
                               previous_token.first == TokenType::Mod;
                               
            if (is_operator)
            {
                throw std::runtime_error{"Invalid operator before ')'"};
            }
            if (previous_token.first == TokenType::Unknown)
            {
                throw std::runtime_error{"')' can't be at the beggining of the expression"};
            }
            if (previous_token.first == TokenType::LParen)
            {
                throw std::runtime_error{"'(' can't be before ')'"};
            }
        }
    
        // Validacion de operandos / numeros
        else if (token.first == TokenType::Int)
        {
            // Verificar que no hayan dos operandos consecutivos
            if (previous_token.first == TokenType::Int || next_token.first == TokenType::Int)
            {
                throw std::runtime_error{"Two consecutive operands"};
            }
        }
        
        // Validación de operadores binarios como - , +
        else if (token.first == TokenType::Add || token.first == TokenType::Sub)    // Antes de + ó -, pueden estar todos los tokens
        {
            // Verificar que no haya un operador al final de la expresión
            if (next_token.first == TokenType::EoF)
            {
                throw std::runtime_error{"Invalid operator at the end of the expression"};
            }

            // Verificar que despues del operador -, + no haya un operador /, *, %
            bool is_operator = next_token.first == TokenType::Mul ||
                               next_token.first == TokenType::Div ||
                               next_token.first == TokenType::Mod;

            if (is_operator)
            {
                throw std::runtime_error{"Invalid operator after '-' or '+'"};
            }
        }

        // Validación de operadores binarios como *, /, % 
        else 
        {
            // Verificar que no haya un operador al final de la expresión
            if (next_token.first == TokenType::EoF)
            {
                throw std::runtime_error{"Invalid operator at the end of the expression"};
            }
            
            // Verificar que no haya operadores al inicio de la expresión
            if (previous_token.first == TokenType::Unknown)
            {
                throw std::runtime_error{"Invalid operator at the beginning of the expression"};
            }
    
            // Verificar que no hayan operadores *, / ó % consecutivos
            if (next_token.first == TokenType::Mul || next_token.first == TokenType::Div || next_token.first == TokenType::Mod)
            {
                throw std::runtime_error{"Invalid token after operator"};
            }
        }

        // Actualizamos los tokens para la siguiente iteración
        previous_token = token;                          // El token actual pasa a ser el anterior
        token = next_token;                              // El siguiente token pasa a ser el actual
        if (next_token.first != TokenType::EoF)          // Si no es el fin de la cadena
        {
            next_token = scanner_for_infix.get_next_token(); // Obtenemos el siguiente token
        }
        
    }
    

    // Una vez la expression infija este validada, procedemos a convertirla a sufijo
    PrecedenceTable precedence{
        {"(", 0},
        {"+", 1},
        {"-", 1},
        {"*", 2},
        {"/", 2},
        {"%", 2}
    };

    std::vector<Token> suffix;    // Vector sufijo para guardar los tokens en su orden definitivo

    Scanner scanner{expression};  // Creamos el scanner para obtener los tokens
    std::stack<Token> stack;      // Pila para guardar los operadores y paréntesis que no se puedan apilar en el vector sufijo de primeras

    token = scanner.get_next_token();  //Obtenemos el primer token

    while (token.first != TokenType::EoF)  //Mientras no sea el fin de la cadena
    {
        if (token.first == TokenType::Unknown) //Comprobamos que no sea desconocido
        {
            throw std::runtime_error{"Unknown token"}; 
        }
        
        if (token.first == TokenType::Int)      // Si es entero lo agregamos al sufijo directamente
        {
            suffix.push_back(token);
        }
        else if (token.first == TokenType::LParen)  // Si es un parentesis izq lo apilamos directamente
        { 
            stack.push(token);
        }
        else if (token.first == TokenType::RParen)  // Si es un paren. der, desapilamos hasta encontrar el paren. izq
        {
            while (!stack.empty() && stack.top().first != TokenType::LParen) // Los operadores que se desapilen se agregan a Suffix
            {
                suffix.push_back(stack.top());
                stack.pop();
            }
            stack.pop();                            // Pop el paren. izq
        }
        else                                        // Si es un operador 
        {
            while (!stack.empty())  // Si la precedencia del operador en el tope es mayor, lo desapilamos y agregamos al vector sufijo
            {    
                if (precedence.lookup(stack.top().second) >= precedence.lookup(token.second))
                {
                    suffix.push_back(stack.top());
                    stack.pop();
                }
                else                 // Hacemos esto para cada operador hasta que el de la cima de la pila sea menor  
                {
                    break;
                } 
            }
            stack.push(token);               // Apilamos el operador
        }
   
        token = scanner.get_next_token();
    }  
    
    while (!stack.empty())                 // Apilo el resto de los operadores al vector suffix 
    {
        suffix.push_back(stack.top());
        stack.pop();
    }

    return suffix;
}

std::shared_ptr<ArithmNode> Parser::build_arithmetic_tree() const
{
    if (this->suffix_expression.empty()) //Arbol vacio
    {
        return nullptr;
    }     

    std::stack<std::shared_ptr<ArithmNode>> stack;          //Pila para guardar los nodos

    for (auto expression : this->suffix_expression)
    {
        if (expression.first == TokenType::Int)     // Si es un operando/entero lo apilamos
        {
            stack.push(std::make_shared<ArithmNode>(make_key(expression.second, Parser::evaluate_integer)));
        }
        else                                        // Si es un operador 
        {
            std::shared_ptr<ArithmNode> node = nullptr; // Nodo que se va a crear
            auto rchild = stack.top(); stack.pop();

            // Si al sacar el elemento en el top quedan 0 elementos en el stack, y ademas tenemos en el operador actual a apilar, suma o resta, 
            // significa que estamos en presencia de un elemetno (0 - x) ó (0 + x), donde el siguiente nodo a apilar, sera el operador actual, 
            // 0 sera el hijo izq del nodo, y el elemento que tenemos en stack, sera nuestra "x" o operando derecho
            if (stack.size() == 0 && (expression.first == TokenType::Add || expression.first == TokenType::Sub)) 
            {
                auto lchild = std::make_shared<ArithmNode>(make_key("0", Parser::evaluate_integer)); //Creamos el nodo int 0
                if (expression.first == TokenType::Add)
                {
                    node = std::make_shared<ArithmNode>(make_key(expression.second, Parser::evaluate_addition), lchild, rchild);
                }
                else 
                {
                    node = std::make_shared<ArithmNode>(make_key(expression.second, Parser::evaluate_subtraction), lchild, rchild);
                }
                stack.push(node); 
                continue;
            }

            auto lchild = stack.top(); stack.pop(); // Sacamos los dos ultimos elementos de la pila 

            if (expression.first == TokenType::Add)   
            {     
                node = std::make_shared<ArithmNode>(make_key(expression.second, Parser::evaluate_addition), lchild, rchild);
            }
            else if (expression.first == TokenType::Sub)
            {
                node = std::make_shared<ArithmNode>(make_key(expression.second, Parser::evaluate_subtraction), lchild, rchild);
            }
            else if (expression.first == TokenType::Mul)
            {
                node = std::make_shared<ArithmNode>(make_key(expression.second, Parser::evaluate_multiplication), lchild, rchild);
            }
            else if (expression.first == TokenType::Div)
            {
                node = std::make_shared<ArithmNode>(make_key(expression.second, Parser::evaluate_division), lchild, rchild);
            }
            else if (expression.first == TokenType::Mod)
            {
                node = std::make_shared<ArithmNode>(make_key(expression.second, Parser::evaluate_module), lchild, rchild);
            }
            else // Si no es un operador conocido 
            {
                throw std::runtime_error{"Unknown operator"};
            } 

            stack.push(node);
        }
    }
    return stack.top(); //El nodo que queda en la cima es el arbol
}