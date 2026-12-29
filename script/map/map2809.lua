local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -5.6
MapInfo.Camera.Z0 = 6.7
MapInfo.Camera.X1 = 10
MapInfo.Camera.Z1 = 20
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5.7,
  Y0 = -2,
  Z0 = 10,
  X1 = -5.9,
  Y1 = 2,
  Z1 = 16,
  Action = 0,
  MapType = 28,
  MapNo = 8,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 2,
  Y0 = -2,
  Z0 = 6.8,
  X1 = 7,
  Y1 = 2,
  Z1 = 6.6,
  Action = 0,
  MapType = 28,
  MapNo = 6,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 0,
  Z = 14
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
  X = -13.87,
  Y = 0.0078,
  Z = -12.94
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(152) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2809.lbn",
    X = 7.6111,
    Y = 0.0078,
    Z = 16.0762
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -4.4448,
  Y = 0.0078,
  Z = 12.9756
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 1.4668,
  Y = 0.0078,
  Z = 15.0139
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 4.6626,
  Y = 0.0078,
  Z = 16.6118
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 4.2866,
  Y = 0.0078,
  Z = 11.9121
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 5.1326,
  Y = 0.0078,
  Z = 9.4683
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 24}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 8
SetFieldBgmNo(4)
