local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 2.95
MapInfo.Camera.Z0 = -5.2
MapInfo.Camera.X1 = 9
MapInfo.Camera.Z1 = 2.5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3,
  Y0 = -2,
  Z0 = -5.1,
  X1 = 9,
  Y1 = 2,
  Z1 = -5.3,
  Action = 0,
  MapType = 30,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 2.9,
  Y0 = -2,
  Z0 = -4,
  X1 = 2.6999999999999997,
  Y1 = 2,
  Z1 = 2.5,
  Action = 0,
  MapType = 30,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3,
  Y0 = -2,
  Z0 = 2.6,
  X1 = 9,
  Y1 = 2,
  Z1 = 2.8000000000000003,
  Action = 0,
  MapType = 30,
  MapNo = 8,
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
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -13.091099999999999,
  Y = 0.0078,
  Z = 15.3026
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 4.9209,
  Y = 0.0078,
  Z = -0.6726
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 6.5884,
  Y = 0.0078,
  Z = -2.4573
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 5.9304,
  Y = 0.0078,
  Z = -4.0249
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 22}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 16}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
if GetGameProgress() == 901 and CheckGameFlag(27) == true or GetGameProgress() == 902 and CheckGameFlag(27) == true then
else
  SetFieldBgmNo(7)
end
