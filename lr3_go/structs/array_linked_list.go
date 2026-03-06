package structs

import (
	"bufio"
	"fmt"
	"os"
)

type ArrayNode struct {
	Data string
	Next int
}

type ArrayLinkedList struct {
	Elements []ArrayNode
	Head     int
	FreeHead int
}

func NewArrayLinkedList() *ArrayLinkedList {
	return &ArrayLinkedList{
		Elements: make([]ArrayNode, 0),
		Head:     -1,
		FreeHead: -1,
	}
}

func (l *ArrayLinkedList) allocateNode(value string) int {
	if l.FreeHead != -1 {
		idx := l.FreeHead
		l.FreeHead = l.Elements[idx].Next
		l.Elements[idx].Data = value
		l.Elements[idx].Next = -1
		return idx
	}
	l.Elements = append(l.Elements, ArrayNode{Data: value, Next: -1})
	return len(l.Elements) - 1
}

func (l *ArrayLinkedList) freeNode(index int) {
	if index < 0 || index >= len(l.Elements) {
		return
	}
	l.Elements[index].Data = ""
	l.Elements[index].Next = l.FreeHead
	l.FreeHead = index
}

func (l *ArrayLinkedList) AddFront(value string) {
	idx := l.allocateNode(value)
	l.Elements[idx].Next = l.Head
	l.Head = idx
}

func (l *ArrayLinkedList) AddBack(value string) {
	idx := l.allocateNode(value)
	if l.Head == -1 {
		l.Head = idx
		return
	}
	curr := l.Head
	for l.Elements[curr].Next != -1 {
		curr = l.Elements[curr].Next
	}
	l.Elements[curr].Next = idx
}

func (l *ArrayLinkedList) Remove(value string) {
	curr := l.Head
	prev := -1

	for curr != -1 {
		if l.Elements[curr].Data == value {
			if prev == -1 {
				l.Head = l.Elements[curr].Next
			} else {
				l.Elements[prev].Next = l.Elements[curr].Next
			}
			toFree := curr
			curr = l.Elements[curr].Next
			l.freeNode(toFree)
			return
		}
		prev = curr
		curr = l.Elements[curr].Next
	}
}

func (l *ArrayLinkedList) Contains(value string) bool {
	curr := l.Head
	for curr != -1 {
		if l.Elements[curr].Data == value {
			return true
		}
		curr = l.Elements[curr].Next
	}
	return false
}

func (l *ArrayLinkedList) Display() {
	if l.Head == -1 {
		fmt.Println("List is empty.")
		return
	}
	curr := l.Head
	for curr != -1 {
		fmt.Print(l.Elements[curr].Data, " ")
		curr = l.Elements[curr].Next
	}
	fmt.Println()
}

func (l *ArrayLinkedList) Size() int {
	count := 0
	curr := l.Head
	for curr != -1 {
		count++
		curr = l.Elements[curr].Next
	}
	return count
}

func (l *ArrayLinkedList) Clear() {
	l.Elements = make([]ArrayNode, 0)
	l.Head = -1
	l.FreeHead = -1
}

func (l *ArrayLinkedList) ReadFile(filename string) error {
	file, err := os.Open(filename)
	if err != nil {
		return fmt.Errorf("could not open file: %w", err)
	}
	defer file.Close()

	scanner := bufio.NewScanner(file)
	for scanner.Scan() {
		l.AddBack(scanner.Text())
	}
	return scanner.Err()
}

func (l *ArrayLinkedList) WriteFile(filename string) error {
	file, err := os.Create(filename)
	if err != nil {
		return fmt.Errorf("could not create file: %w", err)
	}
	defer file.Close()

	writer := bufio.NewWriter(file)
	curr := l.Head
	for curr != -1 {
		fmt.Fprintln(writer, l.Elements[curr].Data)
		curr = l.Elements[curr].Next
	}
	return writer.Flush()
}
