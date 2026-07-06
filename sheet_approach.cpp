
data_list = List();
month_map = map();
rows_map = map();
data_list.add({"row_index" : starting_row, "row_details" : {{"column_index" : 3, "content" : "Total"}, {"column_index" : 4, "content" : "$" + monthly_amount_sold.round(2)}, {"column_index" : 5, "content" : "$" + monthly_total_expense.round(2)}, {"column_index" : 6, "content" : "$" + monthly_profit.round(2)}, {"column_index" : 7, "content" : "$" + (monthly_multiply / monthly_count).round(2)}}});

month_map.put("data", data_list);
rows_map.put(month_name, month_map);
final_data_list = List();
for each
    key in rows_map.keys()
    {
        data_map = rows_map.get(key);
        data = data_map.get("data");
    for each
        block in data
        {
            row_num = block.get("row_index");
            columns_list = block.get("row_details");
        for each
            column in columns_list
            {
                col_num = column.get("column_index");
                content = column.get("content");
                final_data_list.add({"worksheet_id" : "0#", "row" : row_num, "column" : col_num, "content" : content});
                if (final_data_list.size() == 50)
                {
                    paramMap = Map();
                    paramMap.put('method', 'cells.content.set');
                    paramMap.put('worksheet_name', 'Sheet1');
                    paramMap.put('data', final_data_list);
                    resourceId = "7svrsf94a11af78814de08f4c2fdd93c3fda9";
                    response = invokeurl
                        [url:"https://sheet.zoho.com/api/v2/" + resourceId
                                  type:POST
                            parameters:paramMap
                            connection:"zoho_sheet"];
                    final_data_list = List();
                }
            }
        }
    }
info paramMap;
