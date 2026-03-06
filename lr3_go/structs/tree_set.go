package structs

import (
	"bufio"
	"fmt"
	"os"
)

type TreeSetNode struct {
	Value string
	Left  *TreeSetNode
	Right *TreeSetNode
}

type TreeSet struct {
	Root *TreeSetNode
	size int
}

func NewTreeSet() *TreeSet {
	return &TreeSet{
		Root: nil,
		size: 0,
	}
}

func (s *TreeSet) Add(value string) {
	added := false
	s.Root = s.insertRecursive(s.Root, value, &added)
	if added {
		s.size++
	}
}

func (s *TreeSet) insertRecursive(node *TreeSetNode, value string, added *bool) *TreeSetNode {
	if node == nil {
		*added = true
		return &TreeSetNode{Value: value}
	}
	if value < node.Value {
		node.Left = s.insertRecursive(node.Left, value, added)
	} else if value > node.Value {
		node.Right = s.insertRecursive(node.Right, value, added)
	}
	return node
}

func (s *TreeSet) Remove(value string) {
	removed := false
	s.Root = s.removeRecursive(s.Root, value, &removed)
	if removed {
		s.size--
	}
}

func (s *TreeSet) removeRecursive(node *TreeSetNode, value string, removed *bool) *TreeSetNode {
	if node == nil {
		return nil
	}
	if value < node.Value {
		node.Left = s.removeRecursive(node.Left, value, removed)
	} else if value > node.Value {
		node.Right = s.removeRecursive(node.Right, value, removed)
	} else {
		*removed = true
		if node.Left == nil {
			return node.Right
		} else if node.Right == nil {
			return node.Left
		}
		temp := s.findMin(node.Right)
		node.Value = temp.Value
		dummy := false
		node.Right = s.removeRecursive(node.Right, temp.Value, &dummy)
	}
	return node
}

func (s *TreeSet) findMin(node *TreeSetNode) *TreeSetNode {
	for node != nil && node.Left != nil {
		node = node.Left
	}
	return node
}

func (s *TreeSet) Contains(value string) bool {
	return s.containsRecursive(s.Root, value)
}

func (s *TreeSet) containsRecursive(node *TreeSetNode, value string) bool {
	if node == nil {
		return false
	}
	if value == node.Value {
		return true
	}
	if value < node.Value {
		return s.containsRecursive(node.Left, value)
	}
	return s.containsRecursive(node.Right, value)
}

func (s *TreeSet) Size() int {
	return s.size
}

func (s *TreeSet) Clear() {
	s.Root = nil
	s.size = 0
}

func (s *TreeSet) Display() {
	if s.Root == nil {
		fmt.Println("Set is empty.")
		return
	}
	s.displayRecursive(s.Root)
	fmt.Println()
}

func (s *TreeSet) displayRecursive(node *TreeSetNode) {
	if node != nil {
		s.displayRecursive(node.Left)
		fmt.Print(node.Value, " ")
		s.displayRecursive(node.Right)
	}
}

func (s *TreeSet) ReadFile(filename string) error {
	file, err := os.Open(filename)
	if err != nil {
		return fmt.Errorf("could not open file: %w", err)
	}
	defer file.Close()

	scanner := bufio.NewScanner(file)
	for scanner.Scan() {
		s.Add(scanner.Text())
	}
	return scanner.Err()
}

func (s *TreeSet) WriteFile(filename string) error {
	file, err := os.Create(filename)
	if err != nil {
		return fmt.Errorf("could not create file: %w", err)
	}
	defer file.Close()

	writer := bufio.NewWriter(file)
	s.writeRecursive(s.Root, writer)
	return writer.Flush()
}

func (s *TreeSet) writeRecursive(node *TreeSetNode, writer *bufio.Writer) {
	if node != nil {
		s.writeRecursive(node.Left, writer)
		fmt.Fprintln(writer, node.Value)
		s.writeRecursive(node.Right, writer)
	}
}
