local ConfigService = require("api/ConfigService")
local Service = ConfigService:new()
local Section = Service:section("tuyad", "tuyad")
Section:make_primary()
Section.default_options.id.maxlength = 8

local enable = Section:option("enable")
function enable:validate(value)
    return self.dt:is_bool(value)
end

local dev_id = Section:option("deviceId")
dev_id.maxlength = 100
dev_id.minlength = 5
function dev_id:validate(value)
    return self.dt:default_validation(value)
end

local dev_secret = Section:option("deviceSecret")
dev_secret.maxlength = 100
dev_secret.minlength = 5
function dev_secret:validate(value)
    return self.dt:default_validation(value)
end

local prod_id = Section:option("productId")
prod_id.maxlength = 100
prod_id.minlength = 5
function prod_id:validate(value)
    return self.dt:default_validation(value)
end

return Service