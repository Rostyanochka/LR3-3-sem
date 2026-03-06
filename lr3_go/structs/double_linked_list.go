package structs

import (
	"bufio"
	"fmt"
	"os"
)

// DNode represents an element in the DoubleLinkedList
type DNode struct {
	Info    string
	PrevPtr *DNode
	NextPtr *DNode
}

// DoubleLinkedList is a Go implementation of a doubly linked list
type DoubleLinkedList struct {
	FirstNode *DNode
	LastNode  *DNode
}

// NewDoubleLinkedList creates an empty DoubleLinkedList
func NewDoubleLinkedList() *DoubleLinkedList {
	return &DoubleLinkedList{
		FirstNode: nil,
		LastNode:  nil,
	}
}

// IsEmpty returns true if the list is empty
func (dll *DoubleLinkedList) IsEmpty() bool {
	return dll.FirstNode == nil
}

// Clear removes all elements from the list
func (dll *DoubleLinkedList) Clear() {
	dll.FirstNode = nil
	dll.LastNode = nil
}

// AddFront adds a new element to the beginning of the list
func (dll *DoubleLinkedList) AddFront(value string) {
	newNode := &DNode{
		Info:    value,
		PrevPtr: nil,
		NextPtr: dll.FirstNode,
	}

	if dll.FirstNode != nil {
		dll.FirstNode.PrevPtr = newNode
	}
	dll.FirstNode = newNode

	if dll.LastNode == nil {
		dll.LastNode = newNode
	}
}

// AddBack adds a new element to the end of the list
func (dll *DoubleLinkedList) AddBack(value string) {
	newNode := &DNode{
		Info:    value,
		PrevPtr: dll.LastNode,
		NextPtr: nil,
	}

	if dll.LastNode != nil {
		dll.LastNode.NextPtr = newNode
	}
	dll.LastNode = newNode

	if dll.FirstNode == nil {
		dll.FirstNode = newNode
	}
}

// InsertAfter inserts a new value after the specified target value
func (dll *DoubleLinkedList) InsertAfter(targetValue, newValue string) bool {
	current := dll.FirstNode
	for current != nil && current.Info != targetValue {
		current = current.NextPtr
	}

	if current != nil {
		newNode := &DNode{
			Info:    newValue,
			PrevPtr: current,
			NextPtr: current.NextPtr,
		}

		if current.NextPtr != nil {
			current.NextPtr.PrevPtr = newNode
		} else {
			dll.LastNode = newNode
		}
		current.NextPtr = newNode
		return true
	}
	return false
}

// InsertBefore inserts a new value before the specified target value
func (dll *DoubleLinkedList) InsertBefore(targetValue, newValue string) bool {
	current := dll.FirstNode
	for current != nil && current.Info != targetValue {
		current = current.NextPtr
	}

	if current != nil {
		newNode := &DNode{
			Info:    newValue,
			PrevPtr: current.PrevPtr,
			NextPtr: current,
		}

		if current.PrevPtr != nil {
			current.PrevPtr.NextPtr = newNode
		} else {
			dll.FirstNode = newNode
		}
		current.PrevPtr = newNode
		return true
	}
	return false
}

// RemoveFront removes the first element
func (dll *DoubleLinkedList) RemoveFront() {
	if dll.FirstNode == nil {
		return
	}

	dll.FirstNode = dll.FirstNode.NextPtr

	if dll.FirstNode != nil {
		dll.FirstNode.PrevPtr = nil
	} else {
		dll.LastNode = nil
	}
}

// RemoveBack removes the last element
func (dll *DoubleLinkedList) RemoveBack() {
	if dll.LastNode == nil {
		return
	}

	dll.LastNode = dll.LastNode.PrevPtr

	if dll.LastNode != nil {
		dll.LastNode.NextPtr = nil
	} else {
		dll.FirstNode = nil
	}
}

// RemoveAfter removes the node following the target value
func (dll *DoubleLinkedList) RemoveAfter(targetValue string) bool {
	current := dll.FirstNode
	for current != nil && current.Info != targetValue {
		current = current.NextPtr
	}

	if current != nil && current.NextPtr != nil {
		nodeToDelete := current.NextPtr

		current.NextPtr = nodeToDelete.NextPtr
		if nodeToDelete.NextPtr != nil {
			nodeToDelete.NextPtr.PrevPtr = current
		} else {
			dll.LastNode = current
		}
		return true
	}
	return false
}

// RemoveBefore removes the node preceding the target value
func (dll *DoubleLinkedList) RemoveBefore(targetValue string) bool {
	current := dll.FirstNode
	for current != nil && current.Info != targetValue {
		current = current.NextPtr
	}

	if current != nil && current.PrevPtr != nil {
		nodeToDelete := current.PrevPtr

		current.PrevPtr = nodeToDelete.PrevPtr
		if nodeToDelete.PrevPtr != nil {
			nodeToDelete.PrevPtr.NextPtr = current
		} else {
			dll.FirstNode = current
		}
		return true
	}
	return false
}

// RemoveValue removes all nodes containing the specified value
func (dll *DoubleLinkedList) RemoveValue(value string) {
	current := dll.FirstNode
	for current != nil {
		if current.Info == value {
			tempNext := current.NextPtr

			if current.PrevPtr != nil {
				current.PrevPtr.NextPtr = current.NextPtr
			} else {
				dll.FirstNode = current.NextPtr
			}

			if current.NextPtr != nil {
				current.NextPtr.PrevPtr = current.PrevPtr
			} else {
				dll.LastNode = current.PrevPtr
			}

			current = tempNext
		} else {
			current = current.NextPtr
		}
	}
}

// Contains checks if a value exists in the list
func (dll *DoubleLinkedList) Contains(value string) bool {
	current := dll.FirstNode
	for current != nil {
		if current.Info == value {
			return true
		}
		current = current.NextPtr
	}
	return false
}

// ShowForward prints the list forwards
func (dll *DoubleLinkedList) ShowForward() {
	fmt.Print("Двусвязный список (вперед): ")
	current := dll.FirstNode
	for current != nil {
		fmt.Printf("%s <-> ", current.Info)
		current = current.NextPtr
	}
	fmt.Println("NULL")
}

// ShowBackward prints the list backwards
func (dll *DoubleLinkedList) ShowBackward() {
	fmt.Print("Двусвязный список (назад): ")
	current := dll.LastNode
	for current != nil {
		fmt.Printf("%s <-> ", current.Info)
		current = current.PrevPtr
	}
	fmt.Println("NULL")
}

// ReadFile populates the list from a text file
func (dll *DoubleLinkedList) ReadFile(filename string) {
	file, err := os.Open(filename)
	if err != nil {
		fmt.Fprintf(os.Stderr, "ОШИБКА: Не могу открыть файл %s\n", filename)
		return
	}
	defer file.Close()

	dll.Clear()
	scanner := bufio.NewScanner(file)
	for scanner.Scan() {
		line := scanner.Text()
		if line != "" {
			dll.AddBack(line)
		}
	}
	if err := scanner.Err(); err != nil {
		fmt.Fprintf(os.Stderr, "ОШИБКА: Ошибка чтения файла %s\n", filename)
	}
}

// WriteFile writes the list to a text file
func (dll *DoubleLinkedList) WriteFile(filename string) {
	file, err := os.Create(filename)
	if err != nil {
		fmt.Fprintf(os.Stderr, "ОШИБКА: Не могу создать файл %s\n", filename)
		return
	}
	defer file.Close()

	writer := bufio.NewWriter(file)
	current := dll.FirstNode
	for current != nil {
		fmt.Fprintln(writer, current.Info)
		current = current.NextPtr
	}
	writer.Flush()
}
