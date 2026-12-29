local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -0.1
MapInfo.Camera.Z0 = -20
MapInfo.Camera.X1 = 10.1
MapInfo.Camera.Z1 = -4.4
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -0.2,
  Y0 = -2,
  Z0 = -10,
  X1 = -0.4,
  Y1 = 2,
  Z1 = -5,
  Action = 0,
  MapType = 28,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 10.2,
  Y0 = -2,
  Z0 = -16,
  X1 = 10.4,
  Y1 = 2,
  Z1 = -10,
  Action = 0,
  MapType = 28,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5,
  Y0 = -2,
  Z0 = -4.3,
  X1 = 10,
  Y1 = 2,
  Z1 = -4.1,
  Action = 0,
  MapType = 28,
  MapNo = 6,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 0,
  Z = -9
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
if CheckGameFlag(150) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2802.lbn",
    X = 2.7095,
    Y = 0.0078,
    Z = -18.1106
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 3.5513,
  Y = 0.0078,
  Z = -14.8726
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 6.5862,
  Y = 0.0078,
  Z = -14.1252
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 4.1423,
  Y = 0.0078,
  Z = -10.9294
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 0.7585,
  Y = 0.0078,
  Z = -8.4856
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 5.8342,
  Y = 0.0078,
  Z = -8.4856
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
