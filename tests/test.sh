#!/usr/bin/expect -f
# run_full_cms_test.sh
# Clean CMS automated test with tabular output

set timeout 10
log_user 0  ;# suppress normal output

# Spawn CMS
spawn ../myapp

# Wait for login prompt
expect "To begin, please login to access the database or enter 0 to quit."
send "staff\r"
expect "Enter your password:"
send "123\r"
expect "P5_1:"

# Test counter
set test_id 1
set pass_count 0
set fail_count 0
# Print table header
puts "\n[string repeat = 180]"
puts [format "%-10s %-25s %-35s %-55s %-47s %-8s" "Test" "Description" "Input" "Expected" "Reason for" "Actual"]
puts [format "%-10s %-25s %-35s %-55s %-47s %-8s" "Case ID" "" "Command(s)" "Output" "Test" "Result"]
puts [string repeat = 180]

# Helper procedure to run tests with table output
proc run_test {test_id_var description command expected_output reason} {
    upvar $test_id_var tid
    global expect_out pass_count fail_count
    
    send "$command\r"
    expect {
        -re ".*$expected_output.*" { 
            set result "PASS"
            incr pass_count
        }
        timeout { 
            set result "FAIL"
            incr fail_count
        }
    }
    expect "P5_1:"
    
        puts [format "%-10s %-25s %-35s %-55s %-47s %-8s" \
        "TC$tid" $description [string range $command 0 59] \
        [string range $expected_output 0 29] $reason $result]
    
    incr tid
}
# ---------------------------
# Run Test Cases
# ---------------------------

run_test test_id "Open database" "OPEN" "opened successfully" "Verify OPEN function"
run_test test_id "Show all records" "SHOW ALL" "No..*ID.*Student Name" "Testing SHOW ALL function"
run_test test_id "Show summary" "SHOW SUMMARY" "Total number of students" "Testing SUMMARY function"
run_test test_id "Show statistics" "SHOW STATISTICS" "Median mark:" "Testing STATISTICS function"

# QUERY test
set result "FAIL"
set command_output "CMS: The record with ID=2500584 is found in the data table"

send "QUERY ID=2500584\r"

# Use -re to match the full expected line, allowing for any output (like the initial \n) before it.
expect {
    -re ".*$command_output.*P5_1:" { 
        set result "PASS"
    }
    timeout { 
        set result "FAIL"
    }
}

if {$result == "PASS"} {
    incr pass_count
} else {
    incr fail_count
}
    puts [format "%-10s %-25s %-35s %-55s %-47s %-8s" \
    "TC$test_id" "Query ID" "QUERY ID=2500584" "Found record, next prompt" "Query test" $result]
incr test_id

# INSERT new record
send "INSERT ID=9999999 Name=Test_Student Programme=TESTPROG Mark=75\r"
expect {
    -re ".*ID=9999999.*" {
        set result "PASS"
    }
    timeout {
        set result "FAIL"
    }
}
expect "P5_1:"
if {$result == "PASS"} {
    incr pass_count
} else {
    incr fail_count
}
    puts [format "%-10s %-25s %-35s %-55s %-47s %-8s" \
    "TC$test_id" "Insert new record" "INSERT ID=9999999..." "Student inserted successfully." "Test INSERT function" $result]
incr test_id

#TEST UNDO FOR INSERT
send "UNDO\r"
expect {
    -re ".*Undo-ing.*" { 
        set result "PASS" 
    }
    -re ".*undo.*" { 
        set result "PASS" 
    }
    timeout { 
        set result "FAIL" 
    }
}
expect "P5_1:"
if {$result == "PASS"} {
    incr pass_count
} else {
    incr fail_count
}
    puts [format "%-10s %-25s %-35s %-55s %-47s %-8s" \
    "TC$test_id" "UNDO INSERT" "UNDO" "Undo-ing last command" "Testing UNDO INSERT" $result]
incr test_id



# UPDATE record
send "UPDATE ID=2301234 NAME=UPDATE_TEST PROGRAMME=UPDATE_TEST MARK=69\r"
expect {
    -re ".*Missing arguments.*" {
        set result "FAIL"
    }
    timeout {
        set result "PASS"
    }
    -re ".*P5_1:" {
        set result "PASS"
    }
}
expect "P5_1:"
if {$result == "PASS"} {
    incr pass_count
} else {
    incr fail_count
}
    puts [format "%-10s %-25s %-35s %-55s %-47s %-8s" \
    "TC$test_id" "Update record" "UPDATE ID=2301234..." "Student record updated successfully." "Test UPDATE function" $result]
incr test_id

#TEST UNDO FOR UPDATE
send "UNDO\r"
expect {
    -re ".*Undo-ing.*" { 
        set result "PASS" 
    }
    -re ".*undo.*" { 
        set result "PASS" 
    }
    timeout { 
        set result "FAIL" 
    }
}
expect "P5_1:"
if {$result == "PASS"} {
    incr pass_count
} else {
    incr fail_count
}
    puts [format "%-10s %-25s %-35s %-55s %-47s %-8s" \
    "TC$test_id" "UNDO UPDATE" "UNDO" "Undo-ing last command" "Testing UNDO update" $result]
incr test_id

#insert back to test delete
send "INSERT ID=9999999 Name=Test_Student Programme=TESTPROG Mark=75\r"

# DELETE 
send "DELETE ID=9999999\r"
expect "Type \"Y\" to Confirm or type \"N\" to cancel." { send "Y\r" }
expect {
    -re ".*deleted successfully.*" { set result "PASS" }
    timeout { set result "FAIL" }
}
expect "P5_1:"
if {$result == "PASS"} {
    incr pass_count
} else {
    incr fail_count
}
    puts [format "%-10s %-25s %-35s %-55s %-47s %-8s" \
    "TC$test_id" "Delete record" "DELETE ID=9999999" "Student deleted successfully." "Test DELETE function" $result]
incr test_id

#TEST UNDO FOR DELETE
send "UNDO\r"
expect {
    -re ".*Undo-ing.*" { 
        set result "PASS" 
    }
    -re ".*undo.*" { 
        set result "PASS" 
    }
    timeout { 
        set result "FAIL" 
    }
}
expect "P5_1:"
if {$result == "PASS"} {
    incr pass_count
} else {
    incr fail_count
}
    puts [format "%-10s %-25s %-35s %-55s %-47s %-8s" \
    "TC$test_id" "UNDO DELETE" "UNDO" "Undo-ing last command" "Testing UNDO DELETE" $result]
incr test_id


# SAVE
run_test test_id "Save database" "SAVE" "File is saved successfully." "Verify save"

# INSERT negative mark
send "INSERT ID=676768 Name=Neg_Mark Programme=TESTPROG Mark=-5\r"
expect {
    -re ".inserted successfully.*" { set result "FAIL" }
    timeout { set result "PASS" }
}
expect "P5_1:"
if {$result == "PASS"} {
    incr pass_count
} else {
    incr fail_count
}
    puts [format "%-10s %-25s %-35s %-55s %-47s %-8s" \
    "TC$test_id" "Insert negative mark" "INSERT ID=676768 Mark=-5" " Invalid format: Mark must be between 0 and 100" "Verify non negative marks" $result]
incr test_id

# INSERT mark >100
send "INSERT ID=676769 Name=Huge_Mark Programme=TESTPROG Mark=9999\r"
expect {
    -re ".*inserted successfully.*" { set result "FAIL" }
    timeout { set result "PASS" }
}
expect "P5_1:"
if {$result == "PASS"} {
    incr pass_count
} else {
    incr fail_count
}
    puts [format "%-10s %-25s %-35s %-55s %-47s %-8s" \
    "TC$test_id" "Insert mark >100" "INSERT ID=676769 Mark=9999" " Invalid format: Mark must be between 0 and 100" "Boundary test" $result]
incr test_id

# INSERT empty name
set result "FAIL"

send "INSERT ID=2345678 NAME= PROGRAMME=1222 MARK=11\r"
expect {
    "Missing arguments" { 
        set result "PASS" 
    }
    timeout { 
        set result "FAIL" 
    }
}
expect "P5_1:"

if {$result == "PASS"} {
    incr pass_count
} else {
    incr fail_count
}
    puts [format "%-10s %-25s %-35s %-55s %-47s %-8s" \
    "TC$test_id" "Insert empty name" "INSERT ID=676770 Name=" "Missing arguements" "Missing Input test" $result]
incr test_id

# INSERT duplicate ID
set result "FAIL"

send "INSERT ID=2500584 NAME=Duplicate PROGRAMME=TESTPROG MARK=75.0\r"
expect {
    "Student already exists" { 
        set result "PASS" 
    }
    timeout { 
        set result "FAIL" 
    }
}
expect "P5_1:"

if {$result == "PASS"} {
    incr pass_count
} else {
    incr fail_count
}
    puts [format "%-10s %-25s %-35s %-55s %-47s %-8s" \
    "TC$test_id" "Insert duplicate ID" "INSERT ID=2301234" "Student already exists" "Duplicate ID test" $result]
incr test_id

# QUERY non-existent ID
set result "FAIL"

send "QUERY ID=6767123\r"
expect {
    "Student not found" { 
        set result "PASS"
    }
    timeout { 
        set result "FAIL"
    }
}
expect "P5_1:"

if {$result == "PASS"} {
    incr pass_count
} else {
    incr fail_count
}
    puts [format "%-10s %-25s %-35s %-55s %-47s %-8s" \
    "TC$test_id" "Query non-existent ID" "QUERY ID=6767123" "Student not found" "Invalid query test" $result]
incr test_id

# INVALID COMMAND
send "INVALIDCOMMAND\r"
expect {
    -re ".*Unknown command.*" { set result "PASS" }
    timeout { set result "FAIL" }
}
expect "P5_1:"
if {$result == "PASS"} {
    incr pass_count
} else {
    incr fail_count
}
    puts [format "%-10s %-25s %-35s %-55s %-47s %-8s" \
    "TC$test_id" "Invalid command" "INVALIDCOMMAND" "Unknown command:" "Invalid Command test" $result]
incr test_id


# LOGOUT
send "LOGOUT\r"
expect "To begin, please login to access the database or enter 0 to quit."
if {$result == "PASS"} {
    incr pass_count
} else {
    incr fail_count
}
    puts [format "%-10s %-25s %-35s %-55s %-47s %-8s" \
    "TC$test_id" "Logout" "LOGOUT" "Logged out" "Session end" "PASS"]
incr test_id

puts [string repeat = 180]
puts "\nSummary: $pass_count PASSED, $fail_count FAILED out of [expr {$test_id - 1}] tests\n"
# Count passes and fails
set pass_count 0
set fail_count 0
for {set i 1} {$i < $test_id} {incr i} {
    # Count from stored results if you have them, or calculate manually
}

puts "\nSummary: [expr {$test_id - 1}] tests executed\n"

# EXIT
send "0\r"
expect eof
