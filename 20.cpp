
#include <iostream>
using namespace std;

struct Folder
{
    string name;
    Folder *left, *right;
};

// Create a new folder
Folder* createFolder(string name)
{
    Folder* newFolder = new Folder;
    newFolder->name = name;
    newFolder->left = NULL;
    newFolder->right = NULL;

    return newFolder;
}

// Preorder Traversal
void preorder(Folder* root)
{
    if(root == NULL)
    {
        return;
    }

    cout << root->name << " ";
    preorder(root->left);
    preorder(root->right);
}

// Search for a folder
bool searchFolder(Folder* root, string name)
{
    if(root == NULL)
    {
        return false;
    }

    if(root->name == name)
    {
        return true;
    }

    return searchFolder(root->left, name) ||
           searchFolder(root->right, name);
}

// Main Function
int main()
{
    Folder* root = createFolder("Main");

    root->left = createFolder("Documents");
    root->right = createFolder("Pictures");

    root->left->left = createFolder("Notes");
    root->left->right = createFolder("Assignments");

    root->right->left = createFolder("Photos");
    root->right->right = createFolder("Screenshots");

    cout << "Folder Structure (Preorder): ";
    preorder(root);

    string name;

    cout << "\nEnter folder name to search: ";
    cin >> name;

    if(searchFolder(root, name))
    {
        cout << "Folder Found!";
    }
    else
    {
        cout << "Folder Not Found!";
    }

    return 0;
}
