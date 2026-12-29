local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -15
MapInfo.Camera.Z0 = -15
MapInfo.Camera.X1 = 15
MapInfo.Camera.Z1 = 1000
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0.5,
  Y = 0.0078,
  Z = 1.2585,
  Radius = 0.2,
  Action = 1,
  MapType = 92,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -10.26,
  Y = 0.0078,
  Z = -17.14
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(1842) == true and CheckGameFlag(1845) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 11,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub04/sub_0090a.lbn",
    X = 0.0269,
    Y = 0.0078,
    Z = -0.6697
  }
elseif CheckGameFlag(849) == true and CheckGameFlag(845) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 35,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub01/sub_0045a.lbn",
    X = 0.0269,
    Y = 0.0078,
    Z = -0.6697
  }
else
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 11,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/pro0200_16.lbn",
    X = 0.0269,
    Y = 0.0078,
    Z = -0.6697
  }
end
if CheckGameFlag(691) == false and GetGameProgress() >= 700 then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 27,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub03/sub_0077a.lbn",
    X = 0.3598,
    Y = 0.00781,
    Z = 0.48262,
    Rot = 0
  }
end
if GetGameProgress() >= 1400 and CheckGameFlag(1642) == true and (CheckGameFlag(1644) == false or CheckGameFlag(1649) == false) then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 36,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub04/sub_0096a.lbn",
    X = -0.77,
    Y = 0.00781,
    Z = -0.2,
    Rot = 1
  }
elseif GetGameProgress() >= 1400 and CheckGameFlag(1636) == true and CheckGameFlag(1638) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 36,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub02/sub_0062a.lbn",
    X = -0.77,
    Y = 0.00781,
    Z = -0.2,
    Rot = 1
  }
elseif CheckGameFlag(1944) == true then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 36,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub02/sub_0055b.lbn",
    X = -0.88,
    Y = 0.0078,
    Z = -0.08,
    Rot = 1
  }
end
MapInfo.FixNpcInfoNum = local1
if GetGameProgress() == 201 then
  RegistFieldStartScript("/script/event/evt_0202.lbn")
elseif GetGameProgress() == 204 and CheckGameFlag(4) == false then
  RegistFieldStartScript("/script/event/evt_0206.lbn")
elseif GetGameProgress() == 400 and CheckGameFlag(330) == true then
  RegistFieldStartScript("/script/event/evt_0422.lbn")
elseif GetGameProgress() == 402 then
  RegistFieldStartScript("/script/event/evt_0404.lbn")
elseif GetGameProgress() == 419 then
  RegistFieldStartScript("/script/event/evt_0460.lbn")
end
SetFieldBgmNo(9)
