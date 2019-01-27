### "canvasclean" points to the executable from external plotting utility https://gitlab.cern.ch/edreyer/canvascleaner

dir="output/"

#legend vertical:
canvasclean ${dir}HVT_gTl_gTq_3000_ee_obs.dat ${dir}HVT_gTl_gTq_4000_ee_obs.dat ${dir}HVT_gTl_gTq_5000_ee_obs.dat
canvasclean ${dir}HVT_gTl_gTq_3000_ee_exp.dat ${dir}HVT_gTl_gTq_4000_ee_exp.dat ${dir}HVT_gTl_gTq_5000_ee_exp.dat
canvasclean ${dir}HVT_gTl_gTq_3000_mm_obs.dat ${dir}HVT_gTl_gTq_4000_mm_obs.dat ${dir}HVT_gTl_gTq_5000_mm_obs.dat
canvasclean ${dir}HVT_gTl_gTq_3000_mm_exp.dat ${dir}HVT_gTl_gTq_4000_mm_exp.dat ${dir}HVT_gTl_gTq_5000_mm_exp.dat
canvasclean ${dir}HVT_gTl_gTq_3000_ll_obs.dat ${dir}HVT_gTl_gTq_4000_ll_obs.dat ${dir}HVT_gTl_gTq_5000_ll_obs.dat
canvasclean ${dir}HVT_gTl_gTq_3000_ll_exp.dat ${dir}HVT_gTl_gTq_4000_ll_exp.dat ${dir}HVT_gTl_gTq_5000_ll_exp.dat

#legend horizontal:
#canvasclean ${dir}HVT_gTl_gPhi_3000_ee_obs.dat ${dir}HVT_gTl_gPhi_4000_ee_obs.dat ${dir}HVT_gTl_gPhi_5000_ee_obs.dat
#canvasclean ${dir}HVT_gTl_gPhi_3000_ee_exp.dat ${dir}HVT_gTl_gPhi_4000_ee_exp.dat ${dir}HVT_gTl_gPhi_5000_ee_exp.dat
#canvasclean ${dir}HVT_gTl_gPhi_3000_mm_obs.dat ${dir}HVT_gTl_gPhi_4000_mm_obs.dat ${dir}HVT_gTl_gPhi_5000_mm_obs.dat
#canvasclean ${dir}HVT_gTl_gPhi_3000_mm_exp.dat ${dir}HVT_gTl_gPhi_4000_mm_exp.dat ${dir}HVT_gTl_gPhi_5000_mm_exp.dat
#canvasclean ${dir}HVT_gTl_gPhi_3000_ll_obs.dat ${dir}HVT_gTl_gPhi_4000_ll_obs.dat ${dir}HVT_gTl_gPhi_5000_ll_obs.dat
#canvasclean ${dir}HVT_gTl_gPhi_3000_ll_exp.dat ${dir}HVT_gTl_gPhi_4000_ll_exp.dat ${dir}HVT_gTl_gPhi_5000_ll_exp.dat

