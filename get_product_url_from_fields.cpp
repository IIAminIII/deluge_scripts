string standalone.test_get_product_url_from_field()
{
    unique_url_list = {"https://admin.homeespana.co.uk", "https://he-images.b-cdn.net", "https://home-espana-es.b-cdn.net", "https://homeespananewbuild.com"};
    counter = ".".leftpad(5).toList("");
for each
    index i in counter
    {
        products = zoho.crm.getRecords("Products", 50 + i, 200);
    for each
        product in products
        {
            photo_url_list = ifnull(product.get("Photos"), "").replaceAll("\n", ",").toList();
        for each
            url in photo_url_list
            {
                base_url = ifnull(ifnull(url.getSuffix("https://"), "").getPrefix("/"), "");
                if (!unique_url_list.contains("https://" + base_url))
                {
                    unique_url_list.add("https://" + base_url);
                }
            }
        }
    }
unique_url_list = unique_url_list;
info unique_url_list;
return "success";
}