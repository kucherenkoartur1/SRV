#include <iostream>
#include <string>

int main()
{
    std::string s = "01234";

    std::cout << s[s.size() - 1] << std::endl;

    for (int i = s.size() - 2; i >= 0; i--)
    {
        std::cout << s[i] << std::endl;
    }

    return 0;
}