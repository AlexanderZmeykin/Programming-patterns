#include "sql_query_builder.h"
#include <cassert>
#include <iostream>
#include <map>
#include <vector>

int main() 
{
    {
        SqlSelectQueryBuilder qb;
        qb.AddColumn("name").AddColumn("phone");
        qb.AddFrom("students");
        qb.AddWhere("id", "42").AddWhere("name", "John");

        const std::string expected =
            "SELECT name, phone FROM students WHERE id=42 AND name=John;";
        assert(qb.BuildQuery() == expected);
        std::cout << qb.BuildQuery() << "\n";
    }

    {
        SqlSelectQueryBuilder qb;
        qb.AddColumns({ "name", "phone", "email" });
        qb.AddFrom("students");

        const std::string expected =
            "SELECT name, phone, email FROM students;";
        assert(qb.BuildQuery() == expected);
        std::cout << qb.BuildQuery() << "\n";
    }

    {
        SqlSelectQueryBuilder qb;
        qb.AddColumn("name");
        qb.AddFrom("students");
        qb.AddWhere(std::map<std::string, std::string>{
            {"id", "42"},
            { "name", "John" },
            { "age", "20" }
        });

        const std::string expected =
            "SELECT name FROM students WHERE age=20 AND id=42 AND name=John;";
        assert(qb.BuildQuery() == expected);
        std::cout << qb.BuildQuery() << "\n";
    }

    {
        SqlSelectQueryBuilder qb;
        qb.AddWhere("id", "42")
            .AddFrom("students")
            .AddColumns({ "name", "phone" })
            .AddColumn("email")
            .AddWhere(std::map<std::string, std::string>{
                {"name", "John"},
                { "age", "20" }
        });

        const std::string expected =
            "SELECT name, phone, email FROM students "
            "WHERE id=42 AND age=20 AND name=John;";
        assert(qb.BuildQuery() == expected);
        std::cout << qb.BuildQuery() << "\n";
    }

    {
        SqlSelectQueryBuilder qb;
        qb.AddFrom("students");
        qb.AddWhere(std::map<std::string, std::string>{{"id", "42"}});

        const std::string expected = "SELECT * FROM students WHERE id=42;";
        assert(qb.BuildQuery() == expected);
        std::cout << qb.BuildQuery() << "\n";
    }

    {
        SqlSelectQueryBuilder qb;
        qb.AddColumns({ "name" });
        qb.AddFrom("students").AddFrom("teachers");

        const std::string expected = "SELECT name FROM teachers;";
        assert(qb.BuildQuery() == expected);
        std::cout << qb.BuildQuery() << "\n";
    }

    std::cout << "All tests passed!\n";
    return 0;
}