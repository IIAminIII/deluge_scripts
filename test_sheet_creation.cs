string standalone.test_sheet_creation()
{
users = {" ","Tanveer","Raihan","Rahul","Towmir","Ridwan","Rakib","Shawon","Shezan","Aminul","Siam","Karim121212","Arif","Sabbir","Naim","Fahim","Mabruq","Imran","Nusrat","Sadia","Rana","Mithun","Jewel","Ishrat","Nabila","Morshed","Nazmul","Firoz","Tanzim","Kawsar","Riaz","Sumaya","Farhana","Mehedi","MdJalal","Rafiq","Shafiqul","Ehsan","Zia","Kajal","Puja","Rumana","Hasib","Monir","Asif","Saif","Khalid","Murad","Sakib","Fahad","Omar","Yusuf","Anika","Lina","Tania","Rifat","SabbirKhan","Arman","Biplob","Chandni","Dipto","Elahi","Fardin","Gazi","Hridoy","Ifty","Jannat","Kawsar2","Labib","Mamun"};
dates = {"29-Oct-2025","23-Oct-2025","20-Oct-2025","9-Oct-2025","9-Nov-2025","27-Jan-2025","19-Sep-2025","01-Jan-2025","03-Jan-2025","05-Jan-2025","09-Jan-2025","12-Jan-2025","15-Jan-2025","20-Jan-2025","25-Jan-2025","30-Jan-2025","02-Feb-2025","05-Feb-2025","08-Feb-2025","11-Feb-2025","15-Feb-2025","18-Feb-2025","22-Feb-2025","25-Feb-2025","28-Feb-2025","01-Mar-2025","04-Mar-2025","07-Mar-2025","10-Mar-2025","14-Mar-2025","17-Mar-2025","20-Mar-2025","25-Mar-2025","29-Mar-2025","01-Apr-2025","05-Apr-2025","08-Apr-2025","11-Apr-2025","14-Apr-2025","18-Apr-2025","22-Apr-2025","25-Apr-2025","29-Apr-2025","02-May-2025","05-May-2025","08-May-2025","12-May-2025","15-May-2025","19-May-2025","23-May-2025","26-May-2025","30-May-2025","02-Jun-2025","06-Jun-2025","09-Jun-2025","12-Jun-2025","16-Jun-2025","19-Jun-2025","23-Jun-2025","26-Jun-2025","30-Jun-2025","02-Jul-2025","05-Jul-2025","08-Jul-2025","12-Jul-2025","16-Jul-2025","20-Jul-2025","24-Jul-2025","28-Jul-2025","31-Jul-2025","02-Aug-2025","06-Aug-2025","10-Aug-2025","14-Aug-2025","18-Aug-2025","22-Aug-2025","26-Aug-2025","30-Aug-2025","02-Sep-2025","06-Sep-2025","10-Sep-2025","14-Sep-2025","18-Sep-2025","22-Sep-2025","26-Sep-2025","30-Sep-2025","02-Oct-2025","05-Oct-2025","10-Oct-2025","15-Oct-2025","19-Oct-2025","24-Oct-2025","28-Oct-2025","31-Oct-2025","02-Nov-2025","06-Nov-2025","10-Nov-2025","13-Nov-2025","17-Nov-2025","21-Nov-2025","25-Nov-2025","29-Nov-2025","02-Dec-2025","06-Dec-2025","10-Dec-2025","14-Dec-2025","18-Dec-2025","22-Dec-2025","26-Dec-2025","30-Dec-2025"};
param_map = Map();
param_map.put('method','workbook.create');
param_map.put('workbook_name','users workbook');
response = invokeurl
[
	url :"https://sheet.zoho.com/api/v2/create"
	type :POST
	parameters:param_map
	connection:"zoho_sheet"
];
resource_id = ifNull(response.get("resource_id"),"");
column_map = Map();
column_map.put('method','records.columns.insert');
column_map.put('worksheet_name','Sheet1');
column_map.put('column_names',users);
response = invokeurl
[
	url :"https://sheet.zoho.com/api/v2/" + resource_id
	type :POST
	parameters:column_map
	connection:"zoho_sheet"
];
row_map = Map();
row_map.put('method','worksheet.records.add');
row_map.put('worksheet_name','Sheet1');
date_list = List();
for each  day in dates
{
	date_map = Map();
	date_map.put(" ",day);
	date_list.add(date_map);
}
row_map.put('json_data',date_list);
response = invokeurl
[
	url :"https://sheet.zoho.com/api/v2/" + resource_id
	type :POST
	parameters:row_map
	connection:"zoho_sheet"
];
info {"created row":response};
header = Map();
header.put("Accept","application/vnd.api+json");
param_map = {"data":{"attributes":{"resource_id":resource_id,"shared_type":"everyone","role_id":"34"},"type":"permissions"}};
response = invokeurl
[
	url :"https://www.zohoapis.com/workdrive/api/v1/permissions"
	type :POST
	parameters:param_map.toString()
	headers:header
	connection:"zoho_workdrive_conn"
];
data = ifNull(response.get("data"),"");
link = ifNull(data.get("attributes").get("permalink"),"");
info link;
return "success";
}