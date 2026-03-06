package structs

import (
	"bufio"
	"fmt"
	"os"
)

// Node represents an element in the LinkedList
type Node struct {
	Info    string
	NextPtr *Node
}

// LinkedList is a Go implementation of a singly linked list
type LinkedList struct {
	FirstNode *Node
}

// NewLinkedList creates an empty LinkedList
func NewLinkedList() *LinkedList {
	return &LinkedList{
		FirstNode: nil,
	}
}

// AddFront adds a new element to the beginning of the list
func (ll *LinkedList) AddFront(value string) {
	ll.FirstNode = &Node{
		Info:    value,
		NextPtr: ll.FirstNode,
	}
}

// AddBack adds a new element to the end of the list
func (ll *LinkedList) AddBack(value string) {
	newNode := &Node{
		Info:    value,
		NextPtr: nil,
	}
	if ll.FirstNode == nil {
		ll.FirstNode = newNode
		return
	}

	current := ll.FirstNode
	for current.NextPtr != nil {
		current = current.NextPtr
	}
	current.NextPtr = newNode
}

// InsertAfter inserts a new value after the specified target value
func (ll *LinkedList) InsertAfter(targetValue, newValue string) bool {
	current := ll.FirstNode
	for current != nil && current.Info != targetValue {
		current = current.NextPtr
	}

	if current != nil {
		current.NextPtr = &Node{
			Info:    newValue,
			NextPtr: current.NextPtr,
		}
		return true
	}
	return false
}

// InsertBefore inserts a new value before the specified target value
func (ll *LinkedList) InsertBefore(targetValue, newValue string) bool {
	if ll.FirstNode == nil {
		return false
	}

	if ll.FirstNode.Info == targetValue {
		ll.AddFront(newValue)
		return true
	}

	current := ll.FirstNode
	for current.NextPtr != nil && current.NextPtr.Info != targetValue {
		current = current.NextPtr
	}

	if current.NextPtr != nil {
		current.NextPtr = &Node{
			Info:    newValue,
			NextPtr: current.NextPtr,
		}
		return true
	}
	return false
}

// RemoveFront removes the first element
func (ll *LinkedList) RemoveFront() {
	if ll.FirstNode == nil {
		return
	}
	ll.FirstNode = ll.FirstNode.NextPtr
}

// RemoveBack removes the last element
func (ll *LinkedList) RemoveBack() {
	if ll.FirstNode == nil {
		return
	}

	if ll.FirstNode.NextPtr == nil {
		ll.FirstNode = nil
		return
	}

	current := ll.FirstNode
	for current.NextPtr.NextPtr != nil {
		current = current.NextPtr
	}
	current.NextPtr = nil
}

// RemoveAfter removes the node following the target value
func (ll *LinkedList) RemoveAfter(targetValue string) bool {
	current := ll.FirstNode
	for current != nil && current.Info != targetValue {
		current = current.NextPtr
	}

	if current != nil && current.NextPtr != nil {
		current.NextPtr = current.NextPtr.NextPtr
		return true
	}
	return false
}

// RemoveBefore removes the node preceding the target value
func (ll *LinkedList) RemoveBefore(targetValue string) bool {
	if ll.FirstNode == nil || ll.FirstNode.Info == targetValue {
		return false
	}

	if ll.FirstNode.NextPtr != nil && ll.FirstNode.NextPtr.Info == targetValue {
		ll.RemoveFront()
		return true
	}

	current := ll.FirstNode
	for current.NextPtr != nil && current.NextPtr.NextPtr != nil && current.NextPtr.NextPtr.Info != targetValue {
		current = current.NextPtr
	}

	if current.NextPtr != nil && current.NextPtr.NextPtr != nil && current.NextPtr.NextPtr.Info == targetValue {
		current.NextPtr = current.NextPtr.NextPtr
		return true
	}
	return false
}

// RemoveValue removes the first node containing the specified value
func (ll *LinkedList) RemoveValue(value string) {
	if ll.FirstNode == nil {
		return
	}

	if ll.FirstNode.Info == value {
		ll.RemoveFront()
		return
	}

	current := ll.FirstNode
	for current.NextPtr != nil && current.NextPtr.Info != value {
		current = current.NextPtr
	}

	if current.NextPtr != nil {
		current.NextPtr = current.NextPtr.NextPtr
	}
}

// Contains checks if a value exists in the list
func (ll *LinkedList) Contains(value string) bool {
	current := ll.FirstNode
	for current != nil {
		if current.Info == value {
			return true
		}
		current = current.NextPtr
	}
	return false
}

// Show prints the list to standard output
func (ll *LinkedList) Show() {
	fmt.Print("Односвязный список: ")
	current := ll.FirstNode
	for current != nil {
		fmt.Printf("%s -> ", current.Info)
		current = current.NextPtr
	}
	fmt.Println("NULL")
}

// IsEmpty returns true if the list is empty
func (ll *LinkedList) IsEmpty() bool {
	return ll.FirstNode == nil
}

// Clear removes all elements from the list
func (ll *LinkedList) Clear() {
	ll.FirstNode = nil
	// In Go, garbage collection handles the detached nodes
}

// ReadFile populates the list from a text file
func (ll *LinkedList) ReadFile(filename string) {
	file, err := os.Open(filename)
	if err != nil {
		fmt.Fprintf(os.Stderr, "ОШИБКА: Не могу открыть файл %s\n", filename)
		return
	}
	defer file.Close()

	ll.Clear()
	scanner := bufio.NewScanner(file)
	for scanner.Scan() {
		line := scanner.Text()
		if line != "" {
			ll.AddBack(line)
		}
	}
	if err := scanner.Err(); err != nil {
		fmt.Fprintf(os.Stderr, "ОШИБКА: Ошибка чтения файла %s\n", filename)
	}
}

// WriteFile writes the list to a text file
func (ll *LinkedList) WriteFile(filename string) {
	file, err := os.Create(filename)
	if err != nil {
		fmt.Fprintf(os.Stderr, "ОШИБКА: Не могу создать файл %s\n", filename)
		return
	}
	defer file.Close()

	writer := bufio.NewWriter(file)
	current := ll.FirstNode
	for current != nil {
		fmt.Fprintln(writer, current.Info)
		current = current.NextPtr
	}
	writer.Flush()
}
