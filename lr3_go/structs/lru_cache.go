package structs

import (
	"bufio"
	"container/list"
	"fmt"
	"os"
	"strings"
)

type LRUNode struct {
	Key   string
	Value string
}

type LRUCache struct {
	capacity int
	cache    *list.List
	items    map[string]*list.Element
}

func NewLRUCache(capacity int) *LRUCache {
	if capacity <= 0 {
		capacity = 10
	}
	return &LRUCache{
		capacity: capacity,
		cache:    list.New(),
		items:    make(map[string]*list.Element),
	}
}

func (c *LRUCache) Put(key, value string) {
	if elem, ok := c.items[key]; ok {
		c.cache.MoveToFront(elem)
		elem.Value.(*LRUNode).Value = value
		return
	}

	if c.cache.Len() >= c.capacity {
		back := c.cache.Back()
		if back != nil {
			c.cache.Remove(back)
			delete(c.items, back.Value.(*LRUNode).Key)
		}
	}

	elem := c.cache.PushFront(&LRUNode{Key: key, Value: value})
	c.items[key] = elem
}

func (c *LRUCache) Get(key string) (string, error) {
	if elem, ok := c.items[key]; ok {
		c.cache.MoveToFront(elem)
		return elem.Value.(*LRUNode).Value, nil
	}
	return "", fmt.Errorf("key not found")
}

func (c *LRUCache) Remove(key string) {
	if elem, ok := c.items[key]; ok {
		c.cache.Remove(elem)
		delete(c.items, key)
	}
}

func (c *LRUCache) Contains(key string) bool {
	_, ok := c.items[key]
	return ok
}

func (c *LRUCache) Display() {
	if c.cache.Len() == 0 {
		fmt.Println("Cache is empty.")
		return
	}
	for e := c.cache.Front(); e != nil; e = e.Next() {
		node := e.Value.(*LRUNode)
		fmt.Printf("[%s:%s] ", node.Key, node.Value)
	}
	fmt.Println()
}

func (c *LRUCache) Size() int {
	return c.cache.Len()
}

func (c *LRUCache) Clear() {
	c.cache.Init()
	for k := range c.items {
		delete(c.items, k)
	}
}

func (c *LRUCache) ReadFile(filename string) error {
	file, err := os.Open(filename)
	if err != nil {
		return fmt.Errorf("could not open file: %w", err)
	}
	defer file.Close()

	scanner := bufio.NewScanner(file)
	for scanner.Scan() {
		parts := strings.Fields(scanner.Text())
		if len(parts) == 2 {
			c.Put(parts[0], parts[1])
		}
	}
	return scanner.Err()
}

func (c *LRUCache) WriteFile(filename string) error {
	file, err := os.Create(filename)
	if err != nil {
		return fmt.Errorf("could not create file: %w", err)
	}
	defer file.Close()

	writer := bufio.NewWriter(file)
	// Write from least recently used to most to preserve order
	for e := c.cache.Back(); e != nil; e = e.Prev() {
		node := e.Value.(*LRUNode)
		fmt.Fprintf(writer, "%s %s\n", node.Key, node.Value)
	}
	return writer.Flush()
}
