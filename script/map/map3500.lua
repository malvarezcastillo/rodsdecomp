local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -12.5
MapInfo.Camera.Z0 = -11
MapInfo.Camera.X1 = -5.9
MapInfo.Camera.Z1 = -4
if GetGameProgress() >= 414 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = -5.8,
    Y0 = -2,
    Z0 = -7,
    X1 = -5.6,
    Y1 = 2,
    Z1 = -8,
    Action = 0,
    MapType = 35,
    MapNo = 8,
    PosNo = -1
  }
else
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = -5.8,
    Y0 = -2,
    Z0 = -7,
    X1 = -5.6,
    Y1 = 2,
    Z1 = -8,
    Action = 0,
    MapType = 35,
    MapNo = 1,
    PosNo = -1
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 1,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 1,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 2.6,
  Y = 0.0078,
  Z = -10.5
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(121) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre3500.lbn",
    X = -9.840088,
    Y = 0.0078,
    Z = -8.763428
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -10.4868,
  Y = 0.0078,
  Z = -8.0955
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -9.6409,
  Y = 0.0078,
  Z = -6.3096
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -8.4893,
  Y = 0.0078,
  Z = -7.6831
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 25}
if GetGameProgress() >= 415 then
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 24}
end
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 4
SetFieldBgmNo(4)
