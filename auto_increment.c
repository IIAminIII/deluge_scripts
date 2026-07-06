key = "Some_Unique_Key";
set_value = null;
if (set_value != null)
{
    page_no = ifnull(getUrl("https://api.easy-pluginz.com/admin/v2/utils/getincrementalvalue?key=" + key + "&value=" + set_value).get("data"), "0").toLong();
}
else
{
    page_no = ifnull(getUrl("https://api.easy-pluginz.com/admin/v2/utils/getincrementalvalue?key=" + key).get("data"), "0").toLong();
}
