if CheckGameFlag(636) == true and CheckGameFlag(697) == false then
  ChangeScript("/script/sub04/sub_0108p.lbn")
  return
elseif CheckGameFlag(634) == true and GetQuestID() ~= -1 and GetQuestID() ~= 108 then
  ChangeScript("/script/sub04/sub_0108d.lbn")
  return
elseif CheckGameFlag(639) == true then
  ChangeScript("/script/sub04/sub_0108c.lbn")
  return
elseif CheckGameFlag(634) == true then
  ChangeScript("/script/sub04/sub_0108d.lbn")
  return
elseif CheckGameFlag(634) == false then
  ChangeScript("/script/sub04/sub_0108e.lbn")
  return
end
