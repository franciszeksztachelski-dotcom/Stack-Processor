#include <iostream>

struct Node {
    char data;
    Node* next;
    Node(char d, Node* n = nullptr)
        : data(d), next(n) {
    }
};

class List {
public:
    Node* head;
    List() : head(nullptr) {}

    ~List() {
        clear_recursive(head);
    }

    List* clone() const {
        List* newList = new List();

        clone_recursive(head, newList->head);
        return newList;
    }

    void add_front(char c) {
        Node* new_node = new Node(c, head);
        head = new_node;
    }

    bool is_empty() const {
        return (head == nullptr);
    }

    void add_back(char c) {
        add_back_recursive(head, c);
    }

    char remove_front() {
        if (!head) exit(1);
        Node* temp = head;
        char val = temp->data;
        head = head->next;
        delete temp;
        return val;
    }

    char remove_back() {
        if (!head) return '\0';
        if (!head->next) {
            char val = head->data;
            delete head;
            head = nullptr;
            return val;
        }
        return remove_back_recursive(head);
    }

    char get_last_char() const {
        return get_last_char_recursive(head);
    }

    char pop_back() {
        if (!head) return '\0';
        if (!head->next) {
            char val = head->data;
            delete head;
            head = nullptr;
            return val;
        }
        return pop_back_recursive(head);
    }

    void print_reverse() const {
        print_reverse_recursive(head);
    }

private:

    void clone_recursive(Node* source, Node*& target) const {
        if (!source) {
            target = nullptr;
            return;
        }
        else {
            target = new Node(source->data);
            clone_recursive(source->next, target->next);
        }
    }

    char remove_back_recursive(Node* node) {
        if (node->next->next == nullptr) {
            char val = node->next->data;
            delete node->next;
            node->next = nullptr;
            return val;
        }
        return remove_back_recursive(node->next);
    }

    char get_last_char_recursive(Node* node) const {
        if (!node) return '\0';
        if (!node->next) return node->data;
        return get_last_char_recursive(node->next);
    }

    void add_back_recursive(Node*& current, char c) {
        if (!current) {
            current = new Node(c);
            return;
        }
        add_back_recursive(current->next, c);
    }

    char pop_back_recursive(Node* current) {
        if (current->next->next == nullptr) {
            char val = current->next->data;
            delete current->next;
            current->next = nullptr;
            return val;
        }
        return pop_back_recursive(current->next);
    }

    void print_reverse_recursive(Node* node) const {
        if (!node) {
            return;
        }
        if (node->next) {
            print_reverse_recursive(node->next);
        }
        std::cout << node->data;
    }

    void clear_recursive(Node* node) {
        if (!node) return;
        clear_recursive(node->next);
        delete node;
    }
};

struct StackNode {
    List* list;
    StackNode* below;

    explicit StackNode(StackNode* b = nullptr)
        : list(new List()), below(b) {
    }

    StackNode(const StackNode&) = delete;
    StackNode& operator=(const StackNode&) = delete;

    ~StackNode() {
        delete list;
    }
};

class Stack {
    StackNode* top_node;

public:

    Stack() : top_node(nullptr) {}

    ~Stack() {
        delete_nodes_recursive(top_node);
        top_node = nullptr;
    }

    void equal() {
        List* org_a = get_top_list();
        List* list_a;
        if (org_a != nullptr) {
            list_a = org_a->clone();
        }
        else {
            list_a = nullptr;
        }
        pop_list();

        List* org_b = get_top_list();
        List* list_b;
        if (org_b != nullptr) {
            list_b = org_b->clone();
        }
        else {
            list_b = nullptr;
        }
        pop_list();

        if (!list_a && !list_b) {
            push_new_list();
            push_char('1');
            delete list_a;
            delete list_b;
            return;
        }

        if (!list_a || !list_b || !list_a) {
            push_new_list();
            push_char('0');
            delete list_a;
            delete list_b;
            return;
        }

        bool is_negative_a = (list_a->head && list_a->head->data == '-');
        bool is_negative_b = (list_b->head && list_b->head->data == '-');

        clean_list(list_a);
        clean_list(list_b);

        if ((!list_a->head && !list_b->head) ||
            (list_a->head && list_a->head->data == '0' && !list_a->head->next &&
                list_b->head && list_b->head->data == '0' && !list_b->head->next)) {
            push_new_list();
            push_char('1');
            delete list_a;
            delete list_b;
            return;
        }

        if (is_negative_a != is_negative_b) {
            push_new_list();
            push_char('0');
            delete list_a;
            delete list_b;
            return;
        }

        bool are_equal = equal_recursive(list_a->head, list_b->head);

        push_new_list();
        if (are_equal) {
            push_char('1');
        }
        else {
            push_char('0');
        }

        delete list_a;
        delete list_b;
    }

    void more_then() {
        List* org_a = get_top_list();
        List* list_a = org_a->clone();
        pop_list();
        List* org_b = get_top_list();
        List* list_b = org_b->clone();
        pop_list();

        bool is_negative_a = (list_a->head->data == '-');
        bool is_negative_b = (list_b->head->data == '-');

        clean_list(list_a);
        clean_list(list_b);

        if (list_a->head->data == '0' && list_b->head->data == '0') {
            push_new_list();
            push_char('0');
            delete list_a;
            delete list_b;
            return;
        }

        if (is_negative_a && !is_negative_b) {
            push_new_list();
            push_char('0');
            delete list_a;
            delete list_b;
            return;
        }
        if (!is_negative_a && is_negative_b) {
            push_new_list();
            push_char('1');
            delete list_a;
            delete list_b;
            return;
        }

        int length_a = get_length_recursive(list_a->head);
        int length_b = get_length_recursive(list_b->head);

        if (length_a != length_b) {
            push_new_list();
            if ((length_b < length_a && !is_negative_a) ||
                (length_b > length_a && is_negative_b) ||
                (length_b > length_a && is_negative_b && is_negative_a)) {
                push_char('1');
            }
            else {
                push_char('0');
            }
            delete list_a;
            delete list_b;
            return;
        }

        bool BmniejA = false;
        bool found_difference = more_then_recursive(list_a->head, list_b->head, BmniejA);

        if (!found_difference) {
            push_new_list();
            push_char('0');
            delete list_a;
            delete list_b;
            return;
        }

        if (is_negative_a && is_negative_b) {
            BmniejA = !BmniejA;
        }

        push_new_list();
        if (BmniejA) {
            push_char('1');
        }
        else {
            push_char('0');
        }

        delete list_a;
        delete list_b;
    }

    void push_char_front(char c) {
        top_node->list->add_front(c);
    }

    void push_new_list() {
        StackNode* stack_node = new StackNode(top_node);
        top_node = stack_node;
    }

    void pop_list() {
        if (!top_node) {
            return;
        }
        StackNode* temp = top_node;
        top_node = top_node->below;
        delete temp;
    }

    void swap() {
        if (!top_node || !top_node->below) return;
        StackNode* first = top_node;
        StackNode* second = top_node->below;
        first->below = second->below;
        second->below = first;
        top_node = second;
    }

    void print_stack() const {
        print_stack_recursive(top_node, 0);
    }

    void copy_list() {
        if (!top_node) return;
        List* newList = top_node->list->clone();
        top_node = new StackNode(top_node);
        top_node->list = newList;
    }

    int pop_number() {
        if (!top_node || top_node->list->is_empty()) return 0;
        return pop_number_recursive(top_node->list->head);
    }

    void copy_list_at(int pos) {
        StackNode* target = get_node_at(pos);
        if (!target) return;
        List* newList = target->list->clone();
        top_node = new StackNode(top_node);
        top_node->list = newList;
    }

    void push_char(char c) {
        if (!top_node) push_new_list();
        top_node->list->add_back(c);
    }

    char get_first_char() const {
        if (!top_node || top_node->list->is_empty()) {
            return '\0';
        }
        return top_node->list->head->data;
    }

    char remove_front() {
        return top_node->list->remove_front();
    }

    char remove_back() {
        return top_node->list->remove_back();
    }

    char get_last_char() const {
        if (!top_node || top_node->list->is_empty()) {
            return '\0';
        }
        return top_node->list->get_last_char();
    }

    List* get_top_list() {
        if (top_node && top_node->list) {
            return top_node->list;
        }
        return nullptr;
    }

    void append_top_list(List* other) {
        if (!other || !other->head || !top_node || !top_node->list->head) {
            return;
        }

        append_top_list_recursive(other->head);
    }

    void suma() {
        List* org_a = get_top_list();
        List* list_a = org_a->clone();
        pop_list();
        List* org_b = get_top_list();
        List* list_b = org_b->clone();
        pop_list();

        bool is_negative_a = (list_a->head && list_a->head->data == '-');
        bool is_negative_b = (list_b->head && list_b->head->data == '-');

        clean_list(list_a);
        clean_list(list_b);

        List* result = nullptr;

        if (!is_negative_a && !is_negative_b) {
            result = plus_List(list_a, list_b);
        }
        else if (is_negative_a && is_negative_b) {
            result = plus_List(list_a, list_b);
            if (result->head->data != '0') {
                result->add_front('-');
            }
        }
        else {
            if (is_negative_a) {
                result = minus_List(list_b, list_a);
            }
            else {
                result = minus_List(list_a, list_b);
            }
        }

        push_new_list();
        if (!result->head) {
            delete list_a;
            delete list_b;
            delete result;
            return;
        }

        push_char_recursive(result->head);

        delete list_a;
        delete list_b;
        delete result;
    }

private:

    bool is_empty() const {
        return (top_node == nullptr);
    }

    static void clean_recursive(List* list) {
        if (!list || !list->head || !list->head->next) return;
        if (list->head->data == '0') {
            list->remove_front();
            clean_recursive(list);
        }
    }

    char pop_back() {
        if (!top_node || top_node->list->is_empty()) return '\0';
        return top_node->list->pop_back();
    }

    bool equal_recursive(Node* node_a, Node* node_b) {
        if (!node_a && !node_b) return true;

        if (!node_a || !node_b) return false;

        if (node_a->data != node_b->data) return false;

        return equal_recursive(node_a->next, node_b->next);
    }

    int get_length_recursive(Node* node) {
        if (!node) return 0;
        return 1 + get_length_recursive(node->next);
    }

    bool more_then_recursive(Node* node_a, Node* node_b, bool& BmniejA) {
        if (!node_a || !node_b) return false;

        if (node_a->data > node_b->data) {
            BmniejA = true;
            return true;
        }
        else if (node_a->data < node_b->data) {
            BmniejA = false;
            return true;
        }

        return more_then_recursive(node_a->next, node_b->next, BmniejA);
    }

    void reverse_recursive(Node* curr, List* reversed) {
        if (!curr) return;
        reversed->add_front(curr->data);
        reverse_recursive(curr->next, reversed);

    }

    void suma_recursive(Node* curr_a, Node* curr_b, int carry, List* result) {
        if (!curr_a && !curr_b && carry == 0) return;

        int sum = carry;
        Node* next_a = nullptr;
        Node* next_b = nullptr;

        if (curr_a) {
            sum += curr_a->data - '0';
            next_a = curr_a->next;
        }
        if (curr_b) {
            sum += curr_b->data - '0';
            next_b = curr_b->next;
        }

        result->add_front((sum % 10) + '0');
        suma_recursive(next_a, next_b, sum / 10, result);
    }

    List* plus_List(List* a, List* b) {
        List* result = new List();

        List* reversed_a = new List();
        List* reversed_b = new List();

        Node* curr_a = a->head;
        Node* curr_b = b->head;

        reverse_recursive(curr_a, reversed_a);
        reverse_recursive(curr_b, reversed_b);

        curr_a = reversed_a->head;
        curr_b = reversed_b->head;
        int carry = 0;

        suma_recursive(curr_a, curr_b, carry, result);

        delete reversed_a;
        delete reversed_b;

        return result;
    }

    void compare_numbers_recursive(Node* temp_a, Node* temp_b, List*& larger, List*& smaller,
        List* reversed_a, List* reversed_b, bool& is_negative, bool& determined) {
        if (!temp_a || !temp_b || determined) {
            return;
        }

        if (temp_a->data < temp_b->data) {
            larger = reversed_b;
            smaller = reversed_a;
            is_negative = true;
            determined = true;
        }
        else if (temp_a->data > temp_b->data) {
            larger = reversed_a;
            smaller = reversed_b;
            determined = true;
        }
        else {
            compare_numbers_recursive(temp_a->next, temp_b->next, larger, smaller,
                reversed_a, reversed_b, is_negative, determined);
        }
    }

    void minus_List_recursive(Node* curr_a, Node* curr_b, List* result, int& borrow) {
        if (!curr_a) {
            return;
        }

        int digit_a = curr_a->data - '0' - borrow;
        int digit_b = curr_b ? curr_b->data - '0' : 0;

        if (digit_a < digit_b) {
            digit_a += 10;
            borrow = 1;
        }
        else {
            borrow = 0;
        }

        result->add_front((digit_a - digit_b) + '0');
        minus_List_recursive(curr_a->next, curr_b ? curr_b->next : nullptr, result, borrow);
    }

    List* minus_List(List* a, List* b) {
        List* result = new List();
        List* reversed_a = new List();
        List* reversed_b = new List();

        Node* curr_a = a->head;
        Node* curr_b = b->head;

        reverse_recursive(curr_a, reversed_a);
        reverse_recursive(curr_b, reversed_b);


        int borrow = 0;
        bool is_negative = false;

        Node* temp_a = a->head;
        Node* temp_b = b->head;
        int len_a = 0, len_b = 0;

        len_a = get_length(temp_a);
        len_b = get_length(temp_b);

        List* larger;
        List* smaller;

        if (len_a < len_b) {
            larger = reversed_b;
            smaller = reversed_a;
            is_negative = true;
        }
        else if (len_a == len_b) {
            temp_a = a->head;
            temp_b = b->head;
            bool determined = false;

            compare_numbers_recursive(temp_a, temp_b, larger, smaller, reversed_a, reversed_b, is_negative, determined);

            if (!determined) {
                larger = reversed_a;
                smaller = reversed_b;
            }
        }
        else {
            larger = reversed_a;
            smaller = reversed_b;
        }

        minus_List_recursive(larger->head, smaller->head, result, borrow);

        clean_list(result);

        if (is_negative && result->head->data != '0') {
            result->add_front('-');
        }

        delete reversed_a;
        delete reversed_b;

        return result;
    }

    static void clean_list(List* list) {
        if (!list || !list->head) return;

        if (list->head->data == '-') {
            list->remove_front();
        }

        clean_recursive(list);
    }

    void append_top_list_recursive(Node* current) {
        if (!current) {
            return;
        }

        append_top_list_recursive(current->next);

        top_node->list->add_front(current->data);
    }

    void delete_nodes_recursive(StackNode* node) {
        if (!node) return;
        StackNode* next = node->below;
        delete node;
        delete_nodes_recursive(next);
    }

    void push_char_recursive(Node* node) {
        if (!node) return;
        push_char(node->data);
        push_char_recursive(node->next);
    }

    int pop_number_recursive(Node* node) {
        if (!node) return 0;
        if (node->next) {
            return (node->data - '0') * pow(10, get_length(node->next)) + pop_number_recursive(node->next);
        }
        return node->data - '0';
    }

    int get_length(Node* node) const {
        if (!node) return 0;
        return 1 + get_length(node->next);
    }

    StackNode* get_node_at_recursive(StackNode* node, int pos) {
        if (!node || pos <= 0) {
            return node;
        }
        return get_node_at_recursive(node->below, pos - 1);
    }

    StackNode* get_node_at(int pos) {
        return get_node_at_recursive(top_node, pos);
    }

    void print_stack_recursive(StackNode* node, int level) const {
        if (!node) return;
        print_stack_recursive(node->below, level + 1);
        std::cout << level << ": ";
        node->list->print_reverse();
        std::cout << std::endl;
    }

    
};

void push_digits_recursive(Stack& stack, int value) {
    if (value == 0) return;
    stack.push_char_front((value % 10) + '0');
    push_digits_recursive(stack, value / 10);
}

void start(Stack& stack) {
    char data[40000]; 
    std::cin.getline(data, 40000); 
    int program_end = strlen(data);

    for (int i = 0; i < program_end; ++i) {
        char instr = data[i];
        char first_char;
        switch (instr) {
            case '\'':
                stack.push_new_list();
                break;
            case ',':
                stack.pop_list();
                break;
            case ';':
                stack.swap();
                break;
            case '&':
                stack.print_stack();
                break;
            case ':':
                stack.copy_list();
                break;
            case '@': {
                int a = stack.pop_number();
                stack.pop_list();
                stack.copy_list_at(a);
                break;
            }
            case '.': {
                char input;
                std::cin >> input;
                stack.push_char(input);
                
                break;
            }
            case '^':
                first_char = stack.get_first_char();
                if (first_char == '-') {
                    stack.remove_front();
                }
                break;
            case '-': {
                first_char = stack.get_first_char();
                if (first_char != '-') {
                    stack.push_char_front('-');
                }
                else {
                    stack.remove_front();
                }
                break;
            }
            case '>': {
                char front_char = stack.remove_back();
                std::cout << front_char;
                stack.pop_list();
                break;
            }
            case '[': {
                char first_char = stack.get_last_char();
                int ascii_value = (int)first_char;
                stack.pop_list();
                stack.push_new_list();
                if (ascii_value == 0) {
                    stack.push_char_front('0');
                }
                else {
                    push_digits_recursive(stack, ascii_value);
                }
                break;
            }
            case ']': {
                int ascii_value = stack.pop_number();
                stack.pop_list();
                char ascii_char = (char)ascii_value;
                stack.push_new_list();
                stack.push_char(ascii_char);
                break;
            }
            case '$': {
                char first_char = stack.remove_back();
                stack.push_new_list();
                stack.push_char(first_char);
                break;
            }
            case '#': {
                List* top_list = stack.get_top_list();
                List* copied_list = top_list->clone();
                stack.pop_list();
                stack.append_top_list(copied_list);
                break;
            }
            case '~': {
                int instruction_number = i;
                stack.push_new_list();
                if (instruction_number == 0) {
                    stack.push_char('0');
                }
                else {
                    push_digits_recursive(stack, instruction_number);
                }
                break;
            }
            case '!': {
                List* top_list = stack.get_top_list();
                if (!top_list->head || top_list->head->data == '0') {
                    stack.pop_list();
                    stack.push_new_list();
                    stack.push_char('1');
                }
                else {
                    stack.pop_list();
                    stack.push_new_list();
                    stack.push_char('0');
                }
                break;
            }
            case '=': {
                stack.equal();
                break;
            }
            case '<': {
                stack.more_then();
                break;
            }
            case '?': {
                int t = stack.pop_number();
                stack.pop_list();

                List* list_w = stack.get_top_list();

                if (!list_w || !list_w->head) {
                    stack.pop_list();
                    break;
                }

                Node* current = list_w->head;

                if (current->data == '0' && !current->next) {
                    stack.pop_list();
                    break;
                }

                i = t - 1;
                stack.pop_list();
                break;
            }
            case '+': {
                stack.suma();
                break;
            }
            default: {
                stack.push_char(instr);
                break;
            }
        }
    }
}



int main() {
    Stack stack;
    start(stack);
    return 0;
}
