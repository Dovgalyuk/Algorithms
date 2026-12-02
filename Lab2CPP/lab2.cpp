#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include "stack.h"

using namespace std;

Data take(Stack *stack)
{
    const Data value = stack_get(stack);
    stack_pop(stack);
    return value;
}

void arithmetic(Stack *stack, char operation)
{
    const long long right = take(stack);
    const long long left = take(stack);
    if ((operation == '/' || operation == '%') && right == 0)
        throw domain_error("Division by zero");

    long long result;
    switch (operation)
    {
        case '+': result = left + right; break;
        case '-': result = left - right; break;
        case '*': result = left * right; break;
        case '/': result = left / right; break;
        case '%': result = left % right; break;
        default: throw logic_error("Invalid arithmetic operator");
    }

    if (result < numeric_limits<Data>::min() || result > numeric_limits<Data>::max())
        throw overflow_error("Integer overflow");
    stack_push(stack, static_cast<Data>(result));
}

void execute(Stack *stack, const string &word)
{
    if (word.size() == 1 && word[0] >= '0' && word[0] <= '9')
        stack_push(stack, word[0] - '0');
    else if (word.size() == 1 && word.find_first_of("+-*/%") == 0)
        arithmetic(stack, word[0]);
    else if (word == "dup")
        stack_push(stack, stack_get(stack));
    else if (word == "drop")
        take(stack);
    else if (word == "swap")
    {
        const Data top = take(stack);
        const Data second = take(stack);
        stack_push(stack, top);
        stack_push(stack, second);
    }
    else if (word == "over")
    {
        const Data top = take(stack);
        const Data second = stack_get(stack);
        stack_push(stack, top);
        stack_push(stack, second);
    }
    else if (word == "rot")
    {
        const Data top = take(stack);
        const Data second = take(stack);
        const Data third = take(stack);
        stack_push(stack, second);
        stack_push(stack, top);
        stack_push(stack, third);
    }
    else if (word == ".")
        cout << take(stack) << '\n';
    else
        throw invalid_argument("Unknown command");
}

int run(istream &input, Stack *stack)
{
    string word;
    try
    {
        while (input >> word)
            execute(stack, word);
    }
    catch (const exception &error)
    {
        cerr << word << ": " << error.what() << '\n';
        return 1;
    }

    if (input.bad() || !input.eof())
    {
        cerr << "Cannot read the script\n";
        return 1;
    }
    return 0;
}

int main(int argc, char **argv)
{
    if (argc > 2)
    {
        cerr << "Usage: " << argv[0] << " [input file]\n";
        return 1;
    }

    ifstream file;
    if (argc == 2)
    {
        file.open(argv[1]);
        if (!file)
        {
            cerr << "Cannot open file " << argv[1] << '\n';
            return 1;
        }
    }

    istream &input = argc == 2 ? file : cin;
    Stack *stack = stack_create();
    const int status = run(input, stack);
    stack_delete(stack);
    return status;
}
