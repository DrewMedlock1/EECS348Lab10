//String-based calculator by Drew Medlock

#include <string>
#include <regex>
#include <iostream>
#include <fstream>

using namespace std;

// regular expression to check for an optional + or - sign, 1 or more digits, then an optional decimal point then 1 or more digits
const regex double_regex("[+-]?[0-9]+([.][0-9]+)?");

bool check_double(string str){ // uses regex to see if str matches the pattern
    if (regex_match(str, double_regex)){
        return true; // if it is a valid string return true
    } else {
        return false; // else return false
    }
}

// give a string and give it a length, which is the length it will fill to
string add_trailing_zeros(string num, int length){
    string output = num;
    while (output.length() < length){
        output += '0';
    }
    return output;
}

string add_leading_zeros(string num, int length){ // adds zeros to the start until it fills to the given length
    string output = num;
    while (output.length() < length){
        output = '0' + output;
    }
    return output;
}

string pad_double(string num, int wholeLength, int fracLength){ 
    string numWhole = num.substr(0, num.find('.')); // finds the whole part of the string where the string is a double of the form whole.fractional
    numWhole = add_leading_zeros(numWhole, wholeLength); // fills it with 0s till it is the specified length
    string numFrac = ""; // this is the case that there isn't a fractional part yet
    if (fracLength > 0){ // this is if either num had a fractional part
        if (num.find('.') != string::npos){ // if there is a fractional part it changes numFrac to it
            numFrac = num.substr(wholeLength+1);
        }
        numFrac = add_trailing_zeros(numFrac, fracLength); // fills numFrac with zeros either way
        numFrac = '.' + numFrac; // adds the dot back to the fractional part if there is a fractional part
    }
    return numWhole + numFrac; // returns the two parts concatenated
}

int get_whole_length(string num){ // helper function to find the length of the whole part of a whole.fractional string
    int whole_length;
    if (num.find('.') != string::npos){ // if there is a fractional part it is the space of the start to the decimal point
        whole_length = num.find('.');
    } else {
        whole_length = num.length(); // if there isn't a fractional part it is just the whole string
    }
    return whole_length;
}

int get_fractional_length(string num){
    int fractional_length;
    if (num.find('.') != string::npos){ // checks if there is a fractional part
        // this subtracts the length of the whole part of the number and the decimal point from the length of all of the number
        // add one to whole part length to account for the dot
        fractional_length = num.length() - (num.find('.')+1);
    } else {
        fractional_length = 0; // if there isn't just return 0
    }
    return fractional_length;
}

// this function assumes good input, so I check before calling
// it should not be passed to with doubles with signs
string add_string_doubles(string num1, string num2){
    int num1WholeLength = get_whole_length(num1);
    int num2WholeLength = get_whole_length(num2);
    int num1fracLen = get_fractional_length(num1);
    int num2fracLen = get_fractional_length(num2);    
    int wholeLength = max(num1WholeLength, num2WholeLength); // calls functions to find the max whole and fractional length between the 2 nums
    int fractionalLength = max(num1fracLen, num2fracLen);



    num1 = pad_double(num1, wholeLength, fractionalLength); // pads out both nums to align the decimal point
    num2 = pad_double(num2, wholeLength, fractionalLength);
    // can use either numbers length, they should be the same now
    char carry = 0; // define a carry outside the loops to carry outside of them
    string output_num;
    char output_char;
    // these near duplicate loops can't be in a function because of the carry
    if (fractionalLength > 0){ // if there is a fraction run this part
        output_num = "."; // a decimal point starter for the fractional part
        for (int i = num1.length()-1; i > wholeLength; i--){ // starts at the last possible point and goes until the decimal point
            output_char = num1[i] + num2[i] - '0' + carry; // adds the two numbers and then subtracts '0' which is the base of numbers in ascii, then adds the carry which is 1 or 0
            if (output_char > 57){ // if it becomes larger than 57 the ascii code of 9, then we subtract 10, similar to mod, then get a carry
                output_char -= 10;
                carry = 1;
            } else {
                carry = 0; // if the total was less than 10 then there is no carry
            }
            // use output_num.begin() because it has to be an iterator
            output_num.insert(output_num.begin()+1, output_char); // this inserts to be able to do the smallest numbers first then push them back
        }
    }
    int whole_right_index; // the index of the rightside of the whole part of the number
    if (num1.find('.') != string::npos){ // if there is a fractional part it starts at the index to the left
        whole_right_index = num1.find('.') - 1;
    } else { // if there isn't a fractional part it starts at the length -1
        whole_right_index = num1.length() - 1;
    }
    for (int i = whole_right_index; i >= 0; i--){ // goes right to left until the 0 index
        output_char = num1[i] + num2[i] - '0' + carry; // same as the loop before
        if (output_char > 57){
            output_char -= 10;
            carry = 1;
        } else {
            carry = 0;
        }
        output_num.insert(output_num.begin(), output_char);
    }
    if (carry == 1){ // if the carry was 1 at the final addition, then we add a '1' char to the front
        output_num.insert(output_num.begin(), '1');
    }
    return output_num;
}

string subtract_string_doubles(string left, string right){ // using left and right to represent left - right
    int leftWholeLength = get_whole_length(left); // this part is the same logic as addition until the loops
    int rightWholeLength = get_whole_length(right);
    int leftfracLen = get_fractional_length(left);
    int rightfracLen = get_fractional_length(right);    
    int wholeLength = max(leftWholeLength, rightWholeLength);
    int fractionalLength = max(leftfracLen, rightfracLen);


    left = pad_double(left, wholeLength, fractionalLength);
    right = pad_double(right, wholeLength, fractionalLength);
    // can use either numbers length, they should be the same now
    char carry = 0;
    string output_num;
    char output_char;
    // these near duplicate loops can't be in a function because of the carry
    if (fractionalLength > 0){
        output_num = ".";
        for (int i = left.length()-1; i > wholeLength; i--){ // moves the same right to left
            output_char = left[i] - right[i] + '0' - carry; // subtracts the right term from the left term and subtracts a carry instead
            if (output_char < 48){ // if the char is less than 48 the ascii of 0, then we add 10 and get a carry that we will subtract from the next largest num
                output_char += 10;
                carry = 1;
            } else {
                carry = 0;
            }
            // use output_num.begin() because it has to be an iterator
            output_num.insert(output_num.begin()+1, output_char);
        }
    }
    int whole_right_index; // the index of the rightside of the whole part of the number
    if (left.find('.') != string::npos){
        whole_right_index = left.find('.') - 1;
    } else {
        whole_right_index = left.length() - 1;
    }
    for (int i = whole_right_index; i >= 0; i--){ // same as the add function
        output_char = left[i] - right[i] + '0' - carry; // same as the previous subtract loop
        if (output_char < 48){
            output_char += 10;
            carry = 1;
        } else {
            carry = 0;
        }
        output_num.insert(output_num.begin(), output_char);
    }
    return output_num;
}

string remove_trailing_zeros(string num){ // removes any extra zeros
    if (num.find('.') != string::npos){ // first checks if there is a fractional part to remove zeros from
        while (num.back() == '0'){
            num.erase(num.length()-1, 1); // removes a zero from the back until it gets to a num or the decimal point
        }
    }
    return num;
}

string remove_leading_zeros(string num){
    if (num.front() == '-'){ // negative values are likely where this function would be useful so we check if it is negative to add it back
        num.erase(0, 1); // erases the negative sign
        // this while statement will run until length = 1, which is good because calling num.front() on an empty string is undefined
        // if it was all 0's we woud still want to leave one 0
        // it only runs until it reachs a num, or the next location after the num is a decimal point (i.e) 0.x, it would stop
        while (num.length() > 1 and num.front() == '0' and num[1] != '.'){
            num.erase(0, 1);
        }
        num.insert(num.begin(), '-'); // adds the negative sign back
    } else {
        while (num.length() > 1 and num.front() == '0' and num[1] != '.'){ // same as before but without the negative
            num.erase(0, 1);
        }
    }
    return num;
}

string remove_trailing_point(string num){ // if the last value is a decimal point remove it
    if (num.back() == '.'){
        num.erase(num.length()-1, 1);
    }
    return num;
}

string remove_extra_zeros(string num){ // calls all the functions to trim up a number
    num = remove_trailing_zeros(num);
    num = remove_trailing_point(num);
    num = remove_leading_zeros(num);
    if (num.length() == 0){ // if trimming somehow did result in an empty string return "0" for safety
        return "0";
    }
    return num;
}

bool is_magnitude_greater(string left, string right){
    if (left.front() == '-'){ // this erases negatives to make it a magnitude comparison
        left.erase(left.begin());
    }
    if (right.front() == '-'){
        right.erase(right.begin());
    }
    int leftWholeLength = get_whole_length(left); // same as in the subtract function
    int rightWholeLength = get_whole_length(right);
    int leftfracLen = get_fractional_length(left);
    int rightfracLen = get_fractional_length(right);    
    int wholeLength = max(leftWholeLength, rightWholeLength);
    int fractionalLength = max(leftfracLen, rightfracLen);
    left = pad_double(left, wholeLength, fractionalLength);
    right = pad_double(right, wholeLength, fractionalLength);

    for (int i = 0; i < left.length(); i++){ // compares each char in the string till one is greater
        if (left[i] > right[i]){
            return true; // true that left > right
        } else if (left[i] < right[i]){
            return false; // false means right > left
        }
    }
    return true; // this if they happen to be equal return true for the main function's logic
}

int main(){
    // code to get the file open
    cout << "Enter the filename: ";
    string filename;
    getline(cin, filename);
    ifstream input_file(filename); // opens the file from user input
    string line; // placeholder values for reading from the file
    string num1;
    string num2;
    string added_num;
    if (!input_file){ // if the input_file has some error set, we tell the user the file wasn't found and stop running
        cout << "File was not found." << endl;
    } else {
        // code that runs for each line
        while (getline(input_file, line)){ // gets a line from input until getline returns some null value
            if (line.back() == ' ' or line.back() == '\n' or line.back() == '\r'){
                line.erase(line.length()-1,1);
            }
            if (line.find(' ') == string::npos){ // if there isn't a whitespace then we can't delineate 2 numbers
                cout << "Invalid numbers" << endl;
                continue;
            }
            num1 = line.substr(0, line.find(' ')); // finds num1 from the start until the first whitespace
            num2 = line.substr(line.find(' ') + 1); // move the index over to go over the whitespace and substr automatically returns to the end of the str
            // code to remove '+' char from the start of them as it is unncessary
            if (!(check_double(num1) and check_double(num2))){ // this is the case that both nums aren't doubles
                cout << "Invalid numbers" << endl;
                continue;
            }
            if (num1[0] == '+'){ // erases + signs, as that is the default sign of numbers
                num1.erase(num1.begin());
            }
            if (num2[0] == '+'){
                num2.erase(num2.begin());
            }
            num1 = remove_extra_zeros(num1); // removes any potential extra zeros from the input numbers
            num2 = remove_extra_zeros(num2);
            // logic code for which operation to do
            if (num1[0] == '-' and num2[0] == '-'){ // check for both being negative
                added_num = add_string_doubles(num1.substr(1), num2.substr(1)); // pass in the strings without the negative sign
                added_num = remove_extra_zeros(added_num);
                added_num = '-' + added_num; // add the negative back as a negative - negative is adding them
            } else if (num1[0] == '-' or num2[0] == '-'){ // check if just one is negative, which means we have to subtract
                bool is_num1_larger = is_magnitude_greater(num1, num2); // we want to make sure to subtract the smaller number from the bigger

                if (num1[0] == '-'){ // if the first num is the negative number
                    if (is_num1_larger){ // if the larger number is negative subtract the smaller number then add the negative sign
                        added_num = subtract_string_doubles(num1.substr(1), num2);
                        added_num = '-' + added_num;
                    } else { // the num1 is smaller and negative, so we subtract it from num2
                        added_num = subtract_string_doubles(num2, num1.substr(1));
                    }
                } else { // this is the case num2 is negative
                    if (is_num1_larger){ // if num1 is larger we subtract num2 from it
                        added_num = subtract_string_doubles(num1, num2.substr(1));
                    } else { // num 1 is smaller and we subtract num1 from num2 then add the negative back
                        added_num = subtract_string_doubles(num2.substr(1), num1);
                        added_num = '-' + added_num;
                    }
                }
                added_num = remove_extra_zeros(added_num);
            } else { // neither are negative, so we just add them, very simple
                added_num = add_string_doubles(num1, num2);
                added_num = remove_extra_zeros(added_num);
            }
            cout << "Result: " << added_num << endl; // print the result of the addition
        }
        input_file.close(); // close the file once we are done with the file
    }
    return 0;
}