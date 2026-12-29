local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 5
MapInfo.Camera.Z0 = -14
MapInfo.Camera.X1 = 14
MapInfo.Camera.Z1 = -5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.9,
  Y0 = -2.5,
  Z0 = -10.5,
  X1 = 4.7,
  Y1 = 2.5,
  Z1 = -4.5,
  Action = 0,
  MapType = 16,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 11,
  Y0 = -2.5,
  Z0 = -4.9,
  X1 = 13.5,
  Y1 = 2.5,
  Z1 = -4.7,
  Action = 0,
  MapType = 16,
  MapNo = 5,
  PosNo = -1
}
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
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(158) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1602.lbn",
    X = 11.5889,
    Y = 2.0078,
    Z = -10.5225
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 9.2793,
  Y = 0.0078,
  Z = -10.4736
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 6.0835,
  Y = 1.5078,
  Z = -6.9019
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.1514,
  Y = 1.5078,
  Z = -7.7478
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10.7832,
  Y = 1.5078,
  Z = -6.1499
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 12.1902,
  Y = 1.5078,
  Z = -5.8071
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 63}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 64}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 10
SetFieldBgmNo(6)
