# UML: лабораторная работа 5

```mermaid
classDiagram
    class real_array {
        -vector~double~ values
        +set_values(vector~double~)
        +get_values() const
        +get_size() const
    }
    class array_operations {
        <<interface>>
        +max_abs_index(values)*
        +min_abs_index(values)*
        +sum_abs_after_first_negative(values)*
        +compress(values, a, b)*
        +sum_after_first_positive(values)*
        +partition_by_integer_part(values, a, b)*
        +count_in_range(values, a, b)*
        +sum_after_max(values)*
        +sort_by_abs_desc(values)*
        +count_zero(values)*
        +sum_after_min(values)*
        +sort_by_abs_asc(values)*
        +count_greater(values, C)*
        +product_after_max_abs(values)*
    }
    class standard_array_operations
    class array_service {
        -real_array data
        -unique_ptr~array_operations~ operations
        +set_values(values)
        +get_values() const
        +has_values() const
    }
    class console {
        -array_service& data
        -istream& input
        -ostream& output
        +run()
    }
    array_operations <|-- standard_array_operations
    array_service *-- real_array
    array_service *-- array_operations : unique_ptr
    console --> array_service : reference
```
