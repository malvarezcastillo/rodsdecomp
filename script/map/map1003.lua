local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -20
MapInfo.Camera.Z0 = -6.8
MapInfo.Camera.X1 = -6.4
MapInfo.Camera.Z1 = 6.6
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -20,
  Y0 = -2,
  Z0 = -6.7,
  X1 = -6.5,
  Y1 = 2,
  Z1 = -6.9,
  Action = 0,
  MapType = 10,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6.3,
  Y0 = -2,
  Z0 = -6.5,
  X1 = -6.1,
  Y1 = 2,
  Z1 = 6.5,
  Action = 0,
  MapType = 10,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -20,
  Y0 = -2,
  Z0 = 6.7,
  X1 = -6.5,
  Y1 = 2,
  Z1 = 6.9,
  Action = 0,
  MapType = 10,
  MapNo = 6,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -13,
  Y = 0.2,
  Z = 2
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
if CheckGameFlag(145) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1003.lbn",
    X = -12.7722,
    Y = 0.0078,
    Z = -0.47168
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -10.7947,
  Y = 0.0078,
  Z = -3.8617999999999997
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -8.1628,
  Y = 0.0078,
  Z = -2.1699
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -6.9885,
  Y = 0.0078,
  Z = 0.6498999999999999
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -13.0398,
  Y = 0.0078,
  Z = 0.6365000000000001
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -10.22,
  Y = 0.0078,
  Z = 4.1143
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 38}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 61}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 57}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 5
MapInfo.PopTime = 1
if GetGameProgress() == 404 and CheckGameFlag(12) == false then
  SetFieldBgmNo(6)
else
  SetFieldBgmNo(5)
end
