package structs

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
)

// TreeNode represents a node in the BinaryTree
type TreeNode struct {
	Key        int
	LeftChild  *TreeNode
	RightChild *TreeNode
}

// BinaryTree is a Go implementation of a binary search tree (integer keys)
type BinaryTree struct {
	RootNode *TreeNode
}

// NewBinaryTree creates an empty BinaryTree
func NewBinaryTree() *BinaryTree {
	return &BinaryTree{
		RootNode: nil,
	}
}

// Clear removes all elements from the tree
func (bt *BinaryTree) Clear() {
	bt.RootNode = nil
}

// Insert adds a new value to the tree
func (bt *BinaryTree) Insert(value int) {
	bt.RootNode = bt.insertRecursive(bt.RootNode, value)
}

func (bt *BinaryTree) insertRecursive(node *TreeNode, value int) *TreeNode {
	if node == nil {
		return &TreeNode{Key: value}
	}
	if value < node.Key {
		node.LeftChild = bt.insertRecursive(node.LeftChild, value)
	} else if value > node.Key {
		node.RightChild = bt.insertRecursive(node.RightChild, value)
	}
	return node
}

// Search checks if a value exists in the tree
func (bt *BinaryTree) Search(value int) bool {
	return bt.searchRecursive(bt.RootNode, value) != nil
}

func (bt *BinaryTree) searchRecursive(node *TreeNode, value int) *TreeNode {
	if node == nil || node.Key == value {
		return node
	}
	if value < node.Key {
		return bt.searchRecursive(node.LeftChild, value)
	}
	return bt.searchRecursive(node.RightChild, value)
}

func (bt *BinaryTree) findMin(node *TreeNode) *TreeNode {
	for node.LeftChild != nil {
		node = node.LeftChild
	}
	return node
}

// Remove deletes a value from the tree
func (bt *BinaryTree) Remove(value int) {
	bt.RootNode = bt.removeRecursive(bt.RootNode, value)
}

func (bt *BinaryTree) removeRecursive(node *TreeNode, value int) *TreeNode {
	if node == nil {
		return nil
	}

	if value < node.Key {
		node.LeftChild = bt.removeRecursive(node.LeftChild, value)
	} else if value > node.Key {
		node.RightChild = bt.removeRecursive(node.RightChild, value)
	} else {
		if node.LeftChild == nil {
			return node.RightChild
		} else if node.RightChild == nil {
			return node.LeftChild
		}

		temp := bt.findMin(node.RightChild)
		node.Key = temp.Key
		node.RightChild = bt.removeRecursive(node.RightChild, temp.Key)
	}
	return node
}

// PrintInOrder prints the tree nodes in ascending order
func (bt *BinaryTree) PrintInOrder() {
	bt.inorderRecursive(bt.RootNode)
	fmt.Println()
}

func (bt *BinaryTree) inorderRecursive(node *TreeNode) {
	if node != nil {
		bt.inorderRecursive(node.LeftChild)
		fmt.Printf("%d ", node.Key)
		bt.inorderRecursive(node.RightChild)
	}
}

// PrintStructure prints the tree in a visual format
func (bt *BinaryTree) PrintStructure() {
	bt.printTreeRecursive(bt.RootNode, 0)
}

func (bt *BinaryTree) printTreeRecursive(node *TreeNode, space int) {
	const count = 5
	if node == nil {
		return
	}

	space += count
	bt.printTreeRecursive(node.RightChild, space)

	fmt.Println()
	for i := count; i < space; i++ {
		fmt.Print(" ")
	}
	fmt.Printf("%d\n", node.Key)

	bt.printTreeRecursive(node.LeftChild, space)
}

// PrintNodesWithTwoChildren prints nodes that have both left and right children
func (bt *BinaryTree) PrintNodesWithTwoChildren() {
	bt.printTwoChildrenRecursive(bt.RootNode)
	fmt.Println()
}

func (bt *BinaryTree) printTwoChildrenRecursive(node *TreeNode) {
	if node == nil {
		return
	}
	if node.LeftChild != nil && node.RightChild != nil {
		fmt.Printf("%d ", node.Key)
	}
	bt.printTwoChildrenRecursive(node.LeftChild)
	bt.printTwoChildrenRecursive(node.RightChild)
}

// IsFull checks whether every node has either 0 or 2 children
func (bt *BinaryTree) IsFull() bool {
	return bt.isFullRecursive(bt.RootNode)
}

func (bt *BinaryTree) isFullRecursive(node *TreeNode) bool {
	if node == nil {
		return true
	}
	if node.LeftChild == nil && node.RightChild == nil {
		return true
	}
	if node.LeftChild != nil && node.RightChild != nil {
		return bt.isFullRecursive(node.LeftChild) && bt.isFullRecursive(node.RightChild)
	}
	return false
}

// ReadFile populates the tree from a text file
func (bt *BinaryTree) ReadFile(filename string) {
	file, err := os.Open(filename)
	if err != nil {
		fmt.Fprintf(os.Stderr, "ERR: Cannot open %s\n", filename)
		return
	}
	defer file.Close()

	bt.Clear()
	scanner := bufio.NewScanner(file)
	for scanner.Scan() {
		line := scanner.Text()
		if line != "" {
			val, err := strconv.Atoi(line)
			if err == nil {
				bt.Insert(val)
			}
		}
	}
}

// WriteFile writes the tree to a text file (in-order)
func (bt *BinaryTree) WriteFile(filename string) {
	file, err := os.Create(filename)
	if err != nil {
		return
	}
	defer file.Close()

	writer := bufio.NewWriter(file)
	bt.writeRecursive(bt.RootNode, writer)
	writer.Flush()
}

func (bt *BinaryTree) writeRecursive(node *TreeNode, writer *bufio.Writer) {
	if node != nil {
		bt.writeRecursive(node.LeftChild, writer)
		fmt.Fprintln(writer, node.Key)
		bt.writeRecursive(node.RightChild, writer)
	}
}
