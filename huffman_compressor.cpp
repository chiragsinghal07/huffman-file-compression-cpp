#include <iostream>
#include <bits/stdc++.h>
using namespace std;

// A class for Binary tree nodes used in Huffman coding
class BinaryTree {
public:
    char value;
    int freq;
    BinaryTree* left;
    BinaryTree* right;

    BinaryTree(char val, int f) 
    {
        value = val;
        freq = f;
        left = nullptr;
        right = nullptr;
    }

    bool operator<(const BinaryTree& other) const 
    {
        return freq > other.freq;
    }

    bool operator==(const BinaryTree& other) const 
    {
        return freq == other.freq;
    }
};

// A class for HuffmanCode, containing compression and decompression functionalities
class Huffmancode {
private:
    string path;
    vector<BinaryTree*> priorityQueue;
    unordered_map<char, string> huffmanCode;
    unordered_map<string, char> reverseCode;

    // character frequency calculation
    unordered_map<char, int> __frequency_from_text(const string& text) 
    {
        unordered_map<char, int> freqMap;
        for (char c : text) 
        {
            if (freqMap.find(c) == freqMap.end()) 
                freqMap[c] = 1;
            else 
                freqMap[c] += 1;
        }
        return freqMap;
    }

    // Function for creating a min heap
    void __Build_heap(const unordered_map<char, int>& freqMap) 
    {
        for (auto entry : freqMap) 
        {
            char key = entry.first;
            int frequency = entry.second;
            BinaryTree* treeNode = new BinaryTree(key, frequency);
            priorityQueue.push_back(treeNode);
        }
        make_heap(priorityQueue.begin(), priorityQueue.end(), [](const BinaryTree* a, const BinaryTree* b) { return *a < *b; });
    }

    // building the Huffman tree using a priority queue
    void __Build_Binary_Tree() 
    {
        while (priorityQueue.size() > 1) 
        {
            BinaryTree* treeNode1 = priorityQueue.front();
            pop_heap(priorityQueue.begin(), priorityQueue.end(), [](const BinaryTree* a, const BinaryTree* b) { return *a < *b; });
            priorityQueue.pop_back();

            BinaryTree* treeNode2 = priorityQueue.front();
            pop_heap(priorityQueue.begin(), priorityQueue.end(), [](const BinaryTree* a, const BinaryTree* b) { return *a < *b; });
            priorityQueue.pop_back();

            int sum_of_frequency = treeNode1->freq + treeNode2->freq;
            BinaryTree* newTreeNode = new BinaryTree('\0', sum_of_frequency);
            newTreeNode->left = treeNode1;
            newTreeNode->right = treeNode2;

            priorityQueue.push_back(newTreeNode);
            push_heap(priorityQueue.begin(), priorityQueue.end(), [](const BinaryTree* a, const BinaryTree* b) { return *a < *b; });
        }
    }

    // Helper for generating Huffman codes
    void __Build_Binary_Code_Helper(BinaryTree* root, string curr_bits) 
    {
        if (root == nullptr)
            return;

        if (root->value != '\0') 
        {
            huffmanCode[root->value] = curr_bits;
            reverseCode[curr_bits] = root->value;
            return;
        }
        __Build_Binary_Code_Helper(root->left, curr_bits + "0");
        __Build_Binary_Code_Helper(root->right, curr_bits + "1");
    }

    // generating Huffman codes
    void __Build_Binary_Code() 
    {
        BinaryTree* root = priorityQueue.front();
        __Build_Binary_Code_Helper(root, "");
    }

    // encoding input text
    string __Build_encoded_text(const string& text) 
    {
        string encodedData = "";
        for (char c : text)
            encodedData += huffmanCode[c];
        return encodedData;
    }

    // Function for padding the encoded text
    string __Build_Padded_Text(string& encodedData) 
    {
        int padding_value = 8 - encodedData.length() % 8;
        for (int i = 0; i < padding_value; i++)
            encodedData += "0";

        string padded_info = bitset<8>(padding_value).to_string();
        string padded_text = padded_info + encodedData;
        return padded_text;
    }

    // Function for converting the padded text as final array
    vector<unsigned char> _Build_Bytes_Array(const string& padded_text) 
    {
        vector<unsigned char> array;
        for (size_t i = 0; i < padded_text.length(); i += 8) 
        {
            string byte = padded_text.substr(i, 8);
            array.push_back(stoul(byte, nullptr, 2));
        }
        return array;
    }

    // Function to remove the padding from the text
    string __Remove_Padding(const string& text) 
    {
        string padded_info = text.substr(0, 8);
        int padded_value = stoi(padded_info, nullptr, 2);
        string text_without_padding = text.substr(8);
        text_without_padding.erase(text_without_padding.end() - padded_value, text_without_padding.end());
        return text_without_padding;
    }

    // decoding compressed data
    string __Decoded_text(const string& text) 
    {
        string curr_bit = "";
        string decoded_text = "";
        for (char bit : text) 
        {
            curr_bit += bit;
            if (reverseCode.find(curr_bit) != reverseCode.end()) 
            {
                decoded_text += reverseCode[curr_bit];
                curr_bit = "";
            }
        }
        return decoded_text;
    }

public:
    Huffmancode(const string& p) 
    {
        path = p;
    }

    string compression() 
    {
        cout << "Reading input file..." << endl;
        string filename = path.substr(0, path.find_last_of('.'));
        string output_path = filename + ".bin";
        ifstream file(path);
        
        if (!file.is_open()) {
            cout << "Error: File not found!" << endl;
            return "";
        }
        
        ofstream output(output_path, ios::binary);
        string text((istreambuf_iterator<char>(file)), (istreambuf_iterator<char>()));
        file.close();

        cout << "Calculating character frequencies..." << endl;
        unordered_map<char, int> freqMap = __frequency_from_text(text);

        __Build_heap(freqMap);

        cout << "Building Huffman Tree..." << endl;
        __Build_Binary_Tree();

        cout << "Generating Huffman Codes..." << endl;
        __Build_Binary_Code();
        
        cout << "\n--- Huffman Code Table ---" << endl;
        for(auto pair : huffmanCode) {
            if(pair.first == '\n') cout << "\\n : " << pair.second << endl;
            else if(pair.first == ' ') cout << "' ' : " << pair.second << endl;
            else cout << pair.first << " : " << pair.second << endl;
        }
        cout << "--------------------------\n" << endl;

        string encodedData = __Build_encoded_text(text);

        string padded_text = __Build_Padded_Text(encodedData);

        vector<unsigned char> bytes_array = _Build_Bytes_Array(padded_text);
        output.write(reinterpret_cast<const char*>(&bytes_array[0]), bytes_array.size());
        output.close();

        cout << "Compression completed successfully." << endl;
        return output_path;
    }

    string decompression(const string& input_path) 
    {
        cout << "Reading compressed file for decompression..." << endl;
        string filename = input_path.substr(0, input_path.find_last_of('.'));
        string output_path = filename + "_decompressed.txt";
        ifstream file(input_path, ios::binary);
        ofstream output(output_path);

        string bit_string;
        unsigned char byte;
        while (file.read(reinterpret_cast<char*>(&byte), sizeof(byte)))
            bit_string += bitset<8>(byte).to_string();

        string text_after_removing_padding = __Remove_Padding(bit_string);
        string actual_text = __Decoded_text(text_after_removing_padding);
        output << actual_text;
        output.close();

        cout << "Decompression completed successfully." << endl;
        return output_path;
    }
};

int main() 
{
    string path;
    cout << "Enter Path to the file to be compressed: ";
    getline(cin, path);
    if (path.empty()) {
        path = "input_sample.txt";
    }
        
    Huffmancode h(path);
    string compressed_file = h.compression();
    if (!compressed_file.empty()) {
        string decompressed_file = h.decompression(compressed_file);
    }
    return 0;
}
