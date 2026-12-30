#include "sql_query_builder.h"
#include <cassert>
#include <iostream>

int main() 
{
    {
        SqlSelectQueryBuilder query_builder;
        query_builder.AddColumn("name").AddColumn("phone");
        query_builder.AddFrom("students");
        query_builder.AddWhere("id", "42").AddWhere("name", "John");

        const std::string expected =
            "SELECT name, phone FROM students WHERE id=42 AND name=John;";

        assert(query_builder.BuildQuery() == expected);
        std::cout << query_builder.BuildQuery() << "\n";
    }

    {
        SqlSelectQueryBuilder query_builder;
        query_builder.AddFrom("students");
        query_builder.AddWhere("id", "42");

        const std::string expected = "SELECT * FROM students WHERE id=42;";
        assert(query_builder.BuildQuery() == expected);
        std::cout << query_builder.BuildQuery() << "\n";
    }

    {
        SqlSelectQueryBuilder query_builder;
        query_builder.AddColumn("name");
        query_builder.AddFrom("students").AddFrom("teachers");

        const std::string expected = "SELECT name FROM teachers;";
        assert(query_builder.BuildQuery() == expected);
        std::cout << query_builder.BuildQuery() << "\n";
    }

    {
        SqlSelectQueryBuilder query_builder;
        query_builder.AddWhere("id", "42")
            .AddFrom("students")
            .AddColumns({ "name", "phone" })
            .AddWheres({ {"name", "John"}, {"age", "20"} });

        const std::string expected =
            "SELECT name, phone FROM students "
            "WHERE id=42 AND name=John AND age=20;";
        assert(query_builder.BuildQuery() == expected);
        std::cout << query_builder.BuildQuery() << "\n";
    }

    std::cout << "All tests passed!\n";
    return 0;
}