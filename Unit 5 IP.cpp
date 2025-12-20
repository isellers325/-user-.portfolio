function SolveSudoku(board) :

    cell = FindEmptyCell(board)

    if cell does not exist :
        return true        // board is complete

        row = cell.row
        col = cell.col

        for value from 1 to 9:

if IsValid(board, row, col, value) :

    board[row][col] = value

    if SolveSudoku(board) == true :
        return true

        board[row][col] = 0     // undo assignment (backtrack)

        return false                    // no valid value found



        function FindEmptyCell(board) :

        for r from 0 to 8 :
            for c from 0 to 8 :
                if board[r][c] == 0 :
                    return (r, c)

                    return NONE



                    function IsValid(board, row, col, value) :

                    // check row
                    for c from 0 to 8 :
                        if board[row][c] == value :
                            return false

                            // check column
                            for r from 0 to 8 :
                                if board[r][col] == value :
                                    return false

                                    // check 3x3 subgrid
                                    startRow = (row / 3) * 3
                                    startCol = (col / 3) * 3

                                    for r from startRow to startRow + 2:
for c from startCol to startCol + 2 :
    if board[r][c] == value :
        return false

        return true
